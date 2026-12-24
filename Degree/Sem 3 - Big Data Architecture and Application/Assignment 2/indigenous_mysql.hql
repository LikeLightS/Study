CREATE DATABASE IF NOT EXISTS indigenous;
USE indigenous;

CREATE TABLE lng_id (
    lng_code VARCHAR(50),
    a_lng_lat VARCHAR(50),
    a_lng_lng VARCHAR(50),
    lng_uri VARCHAR(255)
);

LOAD DATA LOCAL INFILE 'lng_id.txt'
INTO TABLE lng_id
FIELDS TERMINATED BY '\t';
