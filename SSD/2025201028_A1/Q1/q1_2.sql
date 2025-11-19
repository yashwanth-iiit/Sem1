SELECT 
    stage,
    gender,
    COUNT(*) AS total_students,
    SUM(CASE WHEN status = 'Pass' THEN 1 ELSE 0 END) AS passed_students,
    ROUND(SUM(CASE WHEN status = 'Pass' THEN 1 ELSE 0 END) / COUNT(*) * 100, 2) AS pass_rate_percentage
FROM exam_details
GROUP BY stage, gender
ORDER BY FIELD(stage, 
    'Technical Entrance Test', 
    'IQ Test', 
    'Descriptive Exam', 
    'Face-to-Face Interview');

SELECT 
    stage,
    CASE
        WHEN age BETWEEN 18 AND 20 THEN '18-20'
        WHEN age BETWEEN 21 AND 23 THEN '21-23'
        WHEN age BETWEEN 24 AND 25 THEN '24-25'
        ELSE 'Other'
    END AS age_band,
    COUNT(*) AS total_students,
    SUM(CASE WHEN status = 'Pass' THEN 1 ELSE 0 END) AS passed_students,
    ROUND(SUM(CASE WHEN status = 'Pass' THEN 1 ELSE 0 END) / COUNT(*) * 100, 2) AS pass_rate_percentage
FROM exam_details
GROUP BY stage, age_band
ORDER BY FIELD(stage, 
    'Technical Entrance Test', 
    'IQ Test', 
    'Descriptive Exam', 
    'Face-to-Face Interview'), age_band;

SELECT 
    stage,
    city,
    COUNT(*) AS total_students,
    SUM(CASE WHEN status = 'Pass' THEN 1 ELSE 0 END) AS passed_students,
    ROUND(SUM(CASE WHEN status = 'Pass' THEN 1 ELSE 0 END) / COUNT(*) * 100, 2) AS pass_rate_percentage
FROM exam_details
GROUP BY stage, city
ORDER BY FIELD(stage, 
    'Technical Entrance Test', 
    'IQ Test', 
    'Descriptive Exam', 
    'Face-to-Face Interview'), city;

