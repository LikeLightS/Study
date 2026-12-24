CREATE DATABASE IF NOT EXISTS indigenous;
USE indigenous;

-- Strong Entities
-- lng_id
CREATE EXTERNAL TABLE lng_id (
    lng_code STRING, a_lng_lat STRING,
    a_lng_lng STRING, lng_uri STRING
)
ROW FORMAT DELIMITED FIELDS TERMINATED BY '\t'
STORED AS TEXTFILE LOCATION '/user/hive/warehouse/lng_id';

-- lng_name
CREATE EXTERNAL TABLE lng_name ( lng_name STRING )
ROW FORMAT DELIMITED FIELDS TERMINATED BY '\t'
STORED AS TEXTFILE LOCATION '/user/hive/warehouse/lng_name';

-- lng_synonym
CREATE EXTERNAL TABLE lng_synonym ( lng_synonym STRING )
ROW FORMAT DELIMITED FIELDS TERMINATED BY '\t'
STORED AS TEXTFILE LOCATION '/user/hive/warehouse/lng_synonym';

-- lng_thl
CREATE EXTERNAL TABLE lng_thl ( lng_thl STRING )
ROW FORMAT DELIMITED FIELDS TERMINATED BY '\t'
STORED AS TEXTFILE LOCATION '/user/hive/warehouse/lng_thl';

-- lng_thp
CREATE EXTERNAL TABLE lng_thp ( lng_thp STRING )
ROW FORMAT DELIMITED FIELDS TERMINATED BY '\t'
STORED AS TEXTFILE LOCATION '/user/hive/warehouse/lng_thp';

-- lng_st
CREATE EXTERNAL TABLE lng_st ( lng_st STRING )
ROW FORMAT DELIMITED FIELDS TERMINATED BY '\t'
STORED AS TEXTFILE LOCATION '/user/hive/warehouse/lng_st';


-- Weak Entities
-- rel_code_name
CREATE EXTERNAL TABLE rel_code_name ( lng_code STRING, lng_name STRING )
ROW FORMAT DELIMITED FIELDS TERMINATED BY '\t'
STORED AS TEXTFILE LOCATION '/user/hive/warehouse/rel_code_name';

-- rel_code_synonym
CREATE EXTERNAL TABLE rel_code_synonym ( lng_code STRING, lng_synonym STRING )
ROW FORMAT DELIMITED FIELDS TERMINATED BY '\t'
STORED AS TEXTFILE LOCATION '/user/hive/warehouse/rel_code_synonym';

-- rel_code_thl
CREATE EXTERNAL TABLE rel_code_thl ( lng_code STRING, lng_thl STRING )
ROW FORMAT DELIMITED FIELDS TERMINATED BY '\t'
STORED AS TEXTFILE LOCATION '/user/hive/warehouse/rel_code_thl';

-- rel_code_thp
CREATE EXTERNAL TABLE rel_code_thp ( lng_code STRING, lng_thp STRING )
ROW FORMAT DELIMITED FIELDS TERMINATED BY '\t'
STORED AS TEXTFILE LOCATION '/user/hive/warehouse/rel_code_thp';

-- rel_code_st
CREATE EXTERNAL TABLE rel_code_st ( lng_code STRING, lng_st STRING )
ROW FORMAT DELIMITED FIELDS TERMINATED BY '\t'
STORED AS TEXTFILE LOCATION '/user/hive/warehouse/rel_code_st';
