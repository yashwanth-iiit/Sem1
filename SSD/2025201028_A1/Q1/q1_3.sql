DROP PROCEDURE IF EXISTS GetStudentPerformanceSummary;

DELIMITER //
CREATE PROCEDURE GetStudentPerformanceSummary(IN p_studentId VARCHAR(255))
BEGIN
    SELECT
        CONCAT(e.fname, ' ', e.lname) AS student_name,
        e.stage,
        e.gender,
        e.city,
        e.age,
        e.status AS student_status,
        e.examdate AS student_exam_date,
        
        -- Gender-based pass rate (excluding this student)
        (SELECT CONCAT(ROUND(SUM(CASE WHEN status = 'Pass' THEN 1 ELSE 0 END) * 100.0 / COUNT(*), 2), '%')
         FROM exam_details
         WHERE stage = e.stage AND gender = e.gender AND studentId <> p_studentId) AS gender_pass_rate,
         
        -- City-based pass rate (excluding this student)
        (SELECT CONCAT(ROUND(SUM(CASE WHEN status = 'Pass' THEN 1 ELSE 0 END) * 100.0 / COUNT(*), 2), '%')
         FROM exam_details
         WHERE stage = e.stage AND city = e.city AND studentId <> p_studentId) AS city_pass_rate,
         
        -- Age-band-based pass rate (excluding this student)
        (SELECT CONCAT(ROUND(SUM(CASE WHEN status = 'Pass' THEN 1 ELSE 0 END) * 100.0 / COUNT(*), 2), '%')
         FROM exam_details
         WHERE stage = e.stage AND 
               (CASE 
                   WHEN age BETWEEN 18 AND 20 THEN '18-20'
                   WHEN age BETWEEN 21 AND 23 THEN '21-23'
                   ELSE '24-25'
                END) = 
               (CASE 
                   WHEN e.age BETWEEN 18 AND 20 THEN '18-20'
                   WHEN e.age BETWEEN 21 AND 23 THEN '21-23'
                   ELSE '24-25'
                END)
               AND studentId <> p_studentId) AS age_band_pass_rate
         
    FROM exam_details e
    WHERE e.studentId = p_studentId
    ORDER BY FIELD(e.stage, 'Technical Entrance Test', 'IQ Test', 'Descriptive Exam', 'Face-to-Face Interview');
END //
DELIMITER ;

-- Call GetStudentPerformanceSummary('S202500009');