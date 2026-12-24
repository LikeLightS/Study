austlang = LOAD '/user/hadoop/austlang/austlang_dataset_nh.txt' 
            USING PigStorage('\t') 
            AS (lng_code:chararray, lng_name:chararray, lng_synonym:chararray,
                lng_thl:chararray, lng_thp:chararray, a_lng_lat:chararray,
                a_lng_lng:chararray, lng_st:chararray, lng_uri:chararray);
lng_id = FOREACH austlang GENERATE lng_code, a_lng_lat, a_lng_lng, lng_uri;
STORE lng_id INTO '/user/hive/warehouse/lng_id' USING PigStorage('\t');

