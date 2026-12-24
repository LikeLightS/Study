CREATE EXTERNAL TABLE austlang (
    lng_code STRING, lng_name STRING, lng_synonym STRING, 
    lng_thl STRING, lng_thp STRING, a_lng_lat STRING,
    a_lng_lng STRING, lng_st STRING, lng_uri STRING
)
ROW FORMAT DELIMITED
FIELDS TERMINATED BY '\t'
STORED AS TEXTFILE
LOCATION '/user/hadoop/austlang/';

SELECT COUNT(*) AS total_entries FROM austlang;

