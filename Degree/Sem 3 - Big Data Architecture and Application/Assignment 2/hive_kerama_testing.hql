USE indigenous;

-- Display values of Kerama
SELECT rn.lng_code, rn.lng_name, rs.lng_st, li.a_lng_lat, li.a_lng_lng
FROM lng_id li
LEFT OUTER JOIN rel_code_st rs ON li.lng_code = rs.lng_code
LEFT OUTER JOIN rel_code_synonym rsy ON li.lng_code = rsy.lng_code
LEFT OUTER JOIN rel_code_name rn ON li.lng_code = rn.lng_code
WHERE rsy.lng_synonym LIKE '%Kerama%';
