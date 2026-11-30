-- 1. Buildings intersecting a viewport BBOX.
-- Parameters: $1 = west, $2 = south, $3 = east, $4 = north (EPSG:4326),
--             $5 = maximum number of rows.
SELECT b.id, b.footprint, b.z_ground, b.pv_energy
FROM building AS b
WHERE b.footprint && ST_Transform(ST_MakeEnvelope($1, $2, $3, $4, 4326), 2180)
  AND ST_Intersects(
      b.footprint,
      ST_Transform(ST_MakeEnvelope($1, $2, $3, $4, 4326), 2180)
  )
LIMIT $5;

-- 2. One building and its roof vertices and faces, with child rows returned
--    as ordered JSON arrays. Parameter: $1 = building id.
SELECT
    b.id,
    b.footprint,
    b.z_ground,
    b.pv_energy,
    COALESCE(
        (
            SELECT jsonb_agg(to_jsonb(rv) ORDER BY rv.vertex_no)
            FROM roof_vertex AS rv
            WHERE rv.building_id = b.id
        ),
        '[]'::jsonb
    ) AS roof_vertices,
    COALESCE(
        (
            SELECT jsonb_agg(to_jsonb(rf) ORDER BY rf.face_no)
            FROM roof_face AS rf
            WHERE rf.building_id = b.id
        ),
        '[]'::jsonb
    ) AS roof_faces
FROM building AS b
WHERE b.id = $1;

-- 3. Total building count and the spatial extent transformed to EPSG:4326.
--    extent_4326 is NULL when the building table is empty.
SELECT
    COUNT(*) AS building_count,
    ST_Transform(ST_SetSRID(ST_Extent(footprint)::geometry, 2180), 4326) AS extent_4326
FROM building;
