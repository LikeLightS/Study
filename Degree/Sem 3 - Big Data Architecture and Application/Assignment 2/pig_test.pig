austlang = LOAD '/user/hadoop/austlang/austlang_dataset_nh.txt' 
            USING PigStorage('\t') 
            AS (lng_code:chararray, lng_name:chararray, lng_synonym:chararray,
                lng_thl:chararray, lng_thp:chararray, a_lng_lat:chararray,
                a_lng_lng:chararray, lng_st:chararray, lng_uri:chararray);


-- lng_synonym
filtered = FILTER austlang BY lng_code == 'Y126';
split_synonym = FOREACH filtered GENERATE FLATTEN(TOKENIZE(lng_synonym, ',')) AS synonym;
clean_synonym = FOREACH split_synonym GENERATE TRIM(synonym) AS lng_synonym;
unique_synonym = DISTINCT clean_synonym;
DUMP unique_synonym;

