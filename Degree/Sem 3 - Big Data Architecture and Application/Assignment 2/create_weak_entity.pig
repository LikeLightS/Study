austlang = LOAD '/user/hadoop/austlang/austlang_dataset_nh.txt' 
            USING PigStorage('\t') 
            AS (lng_code:chararray, lng_name:chararray, lng_synonym:chararray,
                lng_thl:chararray, lng_thp:chararray, a_lng_lat:chararray,
                a_lng_lng:chararray, lng_st:chararray, lng_uri:chararray);


-- lng_name
-- Split the lng_name field into multiple names if separated by '/'
split_name = FOREACH austlang GENERATE
    lng_code,
    FLATTEN(TOKENIZE(lng_name, '/')) AS name;

-- Trim extra spaces
clean_name = FOREACH split_name GENERATE
    lng_code,
    TRIM(name) AS lng_name;

-- Store the processed relation
STORE clean_name INTO '/user/hive/warehouse/rel_code_name' USING PigStorage('\t');


-- lng_synonym
split_syn = FOREACH austlang GENERATE lng_code, FLATTEN(TOKENIZE(lng_synonym, ',')) AS syn;
clean_syn = FOREACH split_syn GENERATE lng_code, TRIM(syn) AS lng_synonym;
STORE clean_syn INTO '/user/hive/warehouse/rel_code_synonym' USING PigStorage('\t');


-- lng_thl
split_thl = FOREACH austlang GENERATE lng_code, FLATTEN(TOKENIZE(lng_thl, '/')) AS thl;
clean_thl = FOREACH split_thl GENERATE lng_code, TRIM(thl) AS lng_thl;
STORE clean_thl INTO '/user/hive/warehouse/rel_code_thl' USING PigStorage('\t');


-- lng_thp
split_thp = FOREACH austlang GENERATE lng_code, FLATTEN(TOKENIZE(lng_thp, '/')) AS thp;
clean_thp = FOREACH split_thp GENERATE lng_code, TRIM(thp) AS lng_thp;
STORE clean_thp INTO '/user/hive/warehouse/rel_code_thp' USING PigStorage('\t');


-- lng_st
split_st = FOREACH austlang GENERATE lng_code, FLATTEN(TOKENIZE(lng_st, '/')) AS st;
clean_st = FOREACH split_st GENERATE lng_code, TRIM(st) AS lng_st;
STORE clean_st INTO '/user/hive/warehouse/rel_code_st' USING PigStorage('\t');
