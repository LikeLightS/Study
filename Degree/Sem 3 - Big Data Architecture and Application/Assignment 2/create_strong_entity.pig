austlang = LOAD '/user/hadoop/austlang/austlang_dataset_nh.txt' 
            USING PigStorage('\t') 
            AS (lng_code:chararray, lng_name:chararray, lng_synonym:chararray,
                lng_thl:chararray, lng_thp:chararray, a_lng_lat:chararray,
                a_lng_lng:chararray, lng_st:chararray, lng_uri:chararray);


-- lng_name
-- Split the lng_name field into multiple names if separated by '/'
split_name = FOREACH austlang GENERATE FLATTEN(TOKENIZE(lng_name, '/')) AS name;

-- Trim extra spaces
clean_name = FOREACH split_name GENERATE TRIM(name) AS lng_name;

-- Remove duplicate
unique_name = DISTINCT clean_name;

-- Store the processed relation
STORE unique_name INTO '/user/hive/warehouse/lng_name' USING PigStorage('\t');


-- lng_synonym
split_synonym = FOREACH austlang GENERATE FLATTEN(TOKENIZE(lng_synonym, ',')) AS synonym;
clean_synonym = FOREACH split_synonym GENERATE TRIM(synonym) AS lng_synonym;
unique_synonym = DISTINCT clean_synonym;
STORE unique_synonym INTO '/user/hive/warehouse/lng_synonym' USING PigStorage('\t');

-- lng_thl
split_thl = FOREACH austlang GENERATE FLATTEN(TOKENIZE(lng_thl, '/')) AS thl;
clean_thl = FOREACH split_thl GENERATE TRIM(thl) AS lng_thl;
unique_thl = DISTINCT clean_thl;
STORE unique_thl INTO '/user/hive/warehouse/lng_thl' USING PigStorage('\t');

-- lng_thp
split_thp = FOREACH austlang GENERATE FLATTEN(TOKENIZE(lng_thp, '/')) AS thp;
clean_thp = FOREACH split_thp GENERATE TRIM(thp) AS lng_thp;
unique_thp = DISTINCT clean_thp;
STORE unique_thp INTO '/user/hive/warehouse/lng_thp' USING PigStorage('\t');

-- lng_st
split_st = FOREACH austlang GENERATE FLATTEN(TOKENIZE(lng_st, ',')) AS st;
clean_st = FOREACH split_st GENERATE TRIM(st) AS lng_st;
unique_st = DISTINCT clean_st;
STORE unique_st INTO '/user/hive/warehouse/lng_st' USING PigStorage('\t');
