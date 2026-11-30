CREATE EXTENSION IF NOT EXISTS postgis;

CREATE TABLE building (
    id VARCHAR(64) PRIMARY KEY,
    footprint GEOMETRY(Polygon, 2180) NOT NULL,
    z_ground NUMERIC(6, 2) NOT NULL,
    pv_energy NUMERIC(10, 2) NOT NULL DEFAULT 0
);

CREATE INDEX idx_building_footprint
    ON building
    USING GIST (footprint);

CREATE TABLE roof_vertex (
    building_id VARCHAR(64) NOT NULL REFERENCES building (id) ON DELETE CASCADE,
    vertex_no INT NOT NULL,
    x NUMERIC(10, 2) NOT NULL,
    y NUMERIC(10, 2) NOT NULL,
    z NUMERIC(6, 2) NOT NULL,
    PRIMARY KEY (building_id, vertex_no)
);

CREATE TABLE roof_face (
    building_id VARCHAR(64) NOT NULL REFERENCES building (id) ON DELETE CASCADE,
    face_no INT NOT NULL,
    vertex_nos INT[] NOT NULL,
    area NUMERIC(8, 2) NOT NULL,
    slope NUMERIC(5, 2) NOT NULL,
    azimuth NUMERIC(5, 2) NOT NULL,
    irradiation NUMERIC(8, 2) NOT NULL,
    energy NUMERIC(10, 2) NOT NULL,
    PRIMARY KEY (building_id, face_no)
);
