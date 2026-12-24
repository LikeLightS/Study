-- Create database
CREATE DATABASE IF NOT EXISTS indigenous;
USE indigenous;


-- Strong Entities
-- lng_id
CREATE TABLE lng_id (
    lng_code VARCHAR(50) PRIMARY KEY,
    a_lng_lat VARCHAR(50),
    a_lng_lng VARCHAR(50),
    lng_uri VARCHAR(255)
);

-- lng_name
CREATE TABLE lng_name ( lng_name VARCHAR(255) PRIMARY KEY );

-- lng_synonym
CREATE TABLE lng_synonym ( lng_synonym VARCHAR(255) PRIMARY KEY );

-- lng_thl
CREATE TABLE lng_thl ( lng_thl VARCHAR(255) PRIMARY KEY );

-- lng_thp
CREATE TABLE lng_thp ( lng_thp VARCHAR(255) PRIMARY KEY );

-- lng_st
CREATE TABLE lng_st ( lng_st VARCHAR(50) PRIMARY KEY );

-- Load data
LOAD DATA LOCAL INFILE 'data/lng_id.txt' 
INTO TABLE lng_id FIELDS TERMINATED BY '\t';

-- Load data
LOAD DATA LOCAL INFILE 'data/lng_name.txt'
INTO TABLE lng_name FIELDS TERMINATED BY '\t';

-- Load data
LOAD DATA LOCAL INFILE 'data/lng_synonym.txt'
INTO TABLE lng_synonym FIELDS TERMINATED BY '\t';

-- Load data
LOAD DATA LOCAL INFILE 'data/lng_thl.txt'
INTO TABLE lng_thl FIELDS TERMINATED BY '\t';

-- Load data
LOAD DATA LOCAL INFILE 'data/lng_thp.txt'
INTO TABLE lng_thp FIELDS TERMINATED BY '\t';

-- Load data
LOAD DATA LOCAL INFILE 'data/lng_st.txt'
INTO TABLE lng_st FIELDS TERMINATED BY '\t';


-- Weak Entities
-- rel_code_name
CREATE TABLE rel_code_name (
    IDKey INT AUTO_INCREMENT PRIMARY KEY,
    lng_code VARCHAR(50),
    lng_name VARCHAR(255),
    FOREIGN KEY (lng_code) REFERENCES lng_id(lng_code),
    FOREIGN KEY (lng_name) REFERENCES lng_name(lng_name)
);

-- rel_code_synonym
CREATE TABLE rel_code_synonym (
    IDKey INT AUTO_INCREMENT PRIMARY KEY,
    lng_code VARCHAR(50),
    lng_synonym VARCHAR(255),
    FOREIGN KEY (lng_code) REFERENCES lng_id(lng_code),
    FOREIGN KEY (lng_synonym) REFERENCES lng_synonym(lng_synonym)
);

-- rel_code_thl
CREATE TABLE rel_code_thl (
    IDKey INT AUTO_INCREMENT PRIMARY KEY,
    lng_code VARCHAR(50),
    lng_thl VARCHAR(255),
    FOREIGN KEY (lng_code) REFERENCES lng_id(lng_code),
    FOREIGN KEY (lng_thl) REFERENCES lng_thl(lng_thl)
);

-- rel_code_thp
CREATE TABLE rel_code_thp (
    IDKey INT AUTO_INCREMENT PRIMARY KEY,
    lng_code VARCHAR(50),
    lng_thp VARCHAR(255),
    FOREIGN KEY (lng_code) REFERENCES lng_id(lng_code),
    FOREIGN KEY (lng_thp) REFERENCES lng_thp(lng_thp)
);

-- rel_code_st
CREATE TABLE rel_code_st (
    IDKey INT AUTO_INCREMENT PRIMARY KEY,
    lng_code VARCHAR(50),
    lng_st VARCHAR(50),
    FOREIGN KEY (lng_code) REFERENCES lng_id(lng_code),
    FOREIGN KEY (lng_st) REFERENCES lng_st(lng_st)
);

-- Load data
LOAD DATA LOCAL INFILE 'data/rel_code_name.txt'
INTO TABLE rel_code_name FIELDS TERMINATED BY '\t'
(lng_code, lng_name);

-- Load data
LOAD DATA LOCAL INFILE 'data/rel_code_synonym.txt'
INTO TABLE rel_code_synonym FIELDS TERMINATED BY '\t'
(lng_code, lng_synonym);

-- Load data
LOAD DATA LOCAL INFILE 'data/rel_code_thl.txt'
INTO TABLE rel_code_thl FIELDS TERMINATED BY '\t'
(lng_code, lng_thl);

-- Load data
LOAD DATA LOCAL INFILE 'data/rel_code_thp.txt'
INTO TABLE rel_code_thp FIELDS TERMINATED BY '\t'
(lng_code, lng_thp);

-- Load data
LOAD DATA LOCAL INFILE 'data/rel_code_st.txt'
INTO TABLE rel_code_st FIELDS TERMINATED BY '\t'
(lng_code, lng_st);