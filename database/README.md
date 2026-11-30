# Database

PostgreSQL 15+ with PostGIS 3.x. `01_init.sql` defines the production database
schema and should be run during initialization (for example, from Docker's
`docker-entrypoint-initdb.d`).

`02_seed_example.sql` contains temporary example data for local API and
frontend testing only. Do not load it in production. It is intended to be
removed or replaced by data from the Python + C++ ETL pipeline when the
calculation module is deployed.

## Tables

- `building` stores a building identifier, its polygon footprint, ground
  elevation, and total PV energy. `footprint` uses `GEOMETRY(Polygon, 2180)`;
  `idx_building_footprint` is a GiST index for spatial lookups.
- `roof_vertex` stores each roof vertex's X/Y coordinates and elevation
  (`z`). Its `(building_id, vertex_no)` primary key identifies vertices
  belonging to a building.
- `roof_face` stores each roof face's vertex references, area, slope, azimuth,
  irradiation, and energy. Its `(building_id, face_no)` primary key identifies
  faces belonging to a building.

Both roof tables reference `building(id)` and are deleted automatically when
their building is deleted. Coordinates and elevations are stored in the
specified `NUMERIC` precision; all geometry columns use EPSG:2180 (PL-1992).

## Conventions and queries

`vertex_no` and `face_no` are zero-based. Values in `roof_face.vertex_nos`
refer to `roof_vertex.vertex_no` for the same building.

`queries.sql` contains API examples for viewport filtering, fetching a building
with its roof data, and retrieving the building count and spatial extent. The
viewport query accepts west, south, east, and north in EPSG:4326, then transforms
the bounding box to EPSG:2180. The single-building query returns ordered
`roof_vertices` and `roof_faces` JSON arrays.

## Docker and DevOps

Use `postgis/postgis:15-3.4` or a newer PostgreSQL 15+/PostGIS 3.x image.
The image runs mounted SQL files in filename order when initializing a **new,
empty** data directory. Keep the PostgreSQL data directory on its own
persistent volume. For local API/frontend development, mounting the whole
directory includes both schema and temporary seed:

```yaml
services:
  db:
    image: postgis/postgis:15-3.4
    # Local development only: includes temporary 02_seed_example.sql.
    volumes:
      - ./database:/docker-entrypoint-initdb.d:ro
      - postgres_data:/var/lib/postgresql/data
    # Optional for local development only:
    # ports:
    #   - "127.0.0.1:5432:5432"

volumes:
  postgres_data:
```

For production, mount only the schema file, not the whole `database` directory:

```yaml
services:
  db:
    image: postgis/postgis:15-3.4
    volumes:
      - ./database/01_init.sql:/docker-entrypoint-initdb.d/01_init.sql:ro
      - postgres_data:/var/lib/postgresql/data
```

Keep port `5432` on Docker's internal network in deployed environments; do not
publish it on a public interface. If local access is needed for development,
bind it to `127.0.0.1` as shown. Initialization scripts are not rerun when the
persistent data volume already contains a database.

## Python ETL

Use Psycopg 3 (`psycopg`, for example `psycopg[binary]`) to connect to
PostgreSQL. The ETL joins the calculation's `output.json` with source
`input.json` by building `id`; output data does not contain the footprint.

- From `input.json`, read `buildings[].id` and `buildings[].footprint`.
  The outline coordinates are in EPSG:2180. Build a polygon and serialize it
  as WKT for `building.footprint`.
- From `output.json`, read `buildings[].id`, `buildings[].z_ground`,
  `buildings[].pv_energy`, and `buildings[].roof.vertices`,
  `buildings[].roof.faces`, and `buildings[].roof.pv`.
- For each building, write one `building` row; write each roof vertex as one
  `roof_vertex` row; pair `roof.faces[i]` with `roof.pv[i]` to create the
  corresponding `roof_face` row. Face corner indices become `vertex_nos`.

Integrity and repeatable-write rules:

1. Close the footprint polygon ring before writing: repeat the first coordinate
   as the last coordinate in the WKT. Insert it with SRID `2180`, for example
   with `ST_GeomFromText(%s, 2180)`.
2. Number vertices (`vertex_no`) and faces (`face_no`) from `0` independently
   for each building. Preserve the 1:1 positional correspondence between
   `roof.faces` and `roof.pv`.
3. Save the changes in one transaction. Upsert `building` by `id`, then delete
   and reinsert that building's `roof_vertex` and `roof_face` rows. This makes
   repeated calculations idempotent and avoids leaving stale roof data.

> **Gotowy kontekst do promptu dla AI (Python ETL)**
>
> Zapisz wyniki do PostgreSQL 15+ z PostGIS 3.x przez Psycopg 3 (`psycopg`).
> Kontrakt tabel: `building(id, footprint, z_ground, pv_energy)`,
> `roof_vertex(building_id, vertex_no, x, y, z)` oraz
> `roof_face(building_id, face_no, vertex_nos, area, slope, azimuth,
> irradiation, energy)`. `building.id` jest kluczem głównym; klucze główne
> tabel dachu to odpowiednio `(building_id, vertex_no)` i
> `(building_id, face_no)`. W `input.json` pobierz `buildings[].id` i
> `buildings[].footprint`; w `output.json` pobierz `buildings[].id`,
> `z_ground`, `pv_energy` i `roof.vertices`, `roof.faces`, `roof.pv`.
> Dopasuj input i output po `id`. WKT footprintu musi mieć zamknięty pierścień
> i SRID 2180. `vertex_no` i `face_no` zaczynają się od 0 dla każdego budynku;
> elementy `roof.faces[i]` oraz `roof.pv[i]` opisują tę samą połać. Użyj jednej
> transakcji: UPSERT `building`, usuń poprzednie rekordy dachu dla danego
> `building_id`, a następnie wstaw aktualne rekordy do obu tabel dachu.

## FastAPI and Frontend

Ready-to-adapt spatial queries for the viewport BBOX, one building's details,
and the overall data extent are in [`queries.sql`](./queries.sql). The BBOX
parameters are west, south, east, and north in EPSG:4326; the query transforms
the envelope to EPSG:2180 and uses the spatial index. The detail query returns
the building with ordered `roof_vertices` and `roof_faces` arrays. These queries
can be tested locally against the temporary example building
`00000000-0000-4000-8000-000000000001` after loading `02_seed_example.sql`.
Do not load that seed file in production.

Frontend map bounds are geographic coordinates (EPSG:4326); database
footprints use projected coordinates (EPSG:2180). Keep this distinction at the
API boundary: pass geographic BBOX parameters to the query and transform
geometry as needed for map responses.

> **Gotowy kontekst do promptu dla AI (FastAPI)**
>
> Implementuj API nad PostgreSQL 15+ i PostGIS 3.x. Schemat: `building`:
> `id VARCHAR(64) PRIMARY KEY`, `footprint GEOMETRY(Polygon, 2180)`,
> `z_ground NUMERIC(6,2)`, `pv_energy NUMERIC(10,2)`; `roof_vertex`:
> `building_id`, `vertex_no`, `x`, `y`, `z` z kluczem
> `(building_id, vertex_no)`; `roof_face`: `building_id`, `face_no`,
> `vertex_nos`, `area`, `slope`, `azimuth`, `irradiation`, `energy` z kluczem
> `(building_id, face_no)`. Tabele dachu kaskadowo zależą od `building(id)`.
> Wszystkie geometrie są w EPSG:2180 (PL-1992); BBOX od frontendu jest w
> EPSG:4326 i trzeba przeliczyć go do EPSG:2180. Skorzystaj z gotowych zapytań
> w `database/queries.sql`: wyszukiwanie BBOX, detale jednego budynku i zasięg
> danych. Lokalnie można testować na danych tymczasowych z
> `database/02_seed_example.sql`, w tym na budynku
> `00000000-0000-4000-8000-000000000001`; nie ładuj tych danych na produkcję.
