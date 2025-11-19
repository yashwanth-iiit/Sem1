SELECT 'Technical Entrance Test' AS stage, 'IQ Test' AS next_stage,
       COUNT(DISTINCT tech.studentId) AS students_started,
       COUNT(DISTINCT iq.studentId) AS students_moved,
       CONCAT(
           FLOOR(AVG(TIMESTAMPDIFF(HOUR, tech.examdate, iq.examdate)) / 24), ' days ',
           MOD(FLOOR(AVG(TIMESTAMPDIFF(HOUR, tech.examdate, iq.examdate))), 24), ' hrs'
       ) AS avg_turnaround_time
FROM exam_details tech
LEFT JOIN exam_details iq ON tech.studentId = iq.studentId AND iq.stage = 'IQ Test'
WHERE tech.stage = 'Technical Entrance Test'

UNION ALL

SELECT 'IQ Test','Descriptive Exam',
       COUNT(DISTINCT iq.studentId),
       COUNT(DISTINCT descp.studentId),
       CONCAT(
           FLOOR(AVG(TIMESTAMPDIFF(HOUR, iq.examdate, descp.examdate)) / 24), ' days ',
           MOD(FLOOR(AVG(TIMESTAMPDIFF(HOUR, iq.examdate, descp.examdate))), 24), ' hrs'
       ) AS avg_turnaround_time
FROM exam_details iq
LEFT JOIN exam_details descp ON iq.studentId = descp.studentId AND descp.stage = 'Descriptive Exam'
WHERE iq.stage = 'IQ Test'

UNION ALL

SELECT 'Descriptive Exam','Face-to-Face Interview',
       COUNT(DISTINCT descp.studentId),
       COUNT(DISTINCT face.studentId),
       CONCAT(
           FLOOR(AVG(TIMESTAMPDIFF(HOUR, descp.examdate, face.examdate)) / 24), ' days ',
           MOD(FLOOR(AVG(TIMESTAMPDIFF(HOUR, descp.examdate, face.examdate))), 24), ' hrs'
       ) AS avg_turnaround_time
FROM exam_details descp
LEFT JOIN exam_details face ON descp.studentId = face.studentId AND face.stage = 'Face-to-Face Interview'
WHERE descp.stage = 'Descriptive Exam'

UNION ALL

SELECT 'Face-to-Face Interview','NA',
       COUNT(DISTINCT studentId),
       SUM(CASE WHEN status = 'Pass' THEN 1 ELSE 0 END) AS students_moved,
       'NA' AS avg_turnaround_hours
FROM exam_details
WHERE stage = 'Face-to-Face Interview';
