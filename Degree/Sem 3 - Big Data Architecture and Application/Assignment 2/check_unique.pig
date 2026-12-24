data = LOAD '/user/hadoop/austlang/austlang_dataset_nh.txt'
    USING PigStorage('\t')
    AS (lng_code:chararray, lng_name:chararray, lng_synonym:chararray,
        lng_thl:chararray, lng_thp:chararray, a_lng_lat:chararray,
        a_lng_lng:chararray, lng_st:chararray, lng_uri:chararray);

grouped = GROUP data BY lng_code;
counted = FOREACH grouped GENERATE group AS lng_code, COUNT(data) AS count;
single = FILTER counted BY count == 1;

-- Count how many lng_code appear exactly once
result = FOREACH (GROUP single ALL) GENERATE COUNT(single) AS num_unique;

DUMP result;

