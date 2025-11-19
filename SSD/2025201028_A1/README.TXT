This file contains 2 folders Q1 and Q2 having solutions for Q1 and Q2 of assignment respectively.

Q1 - Student exam related SQL Questions.
    1. q1_1.sql : contains solution for 1st question under q1. It uses "LEFT JOIN" and "UNION" statements to obtain results.
    2. q1_2.sql : contains solution to 2nd question under q1.
        - It has 3 queries - 
            1. 1st gives gender wise results.
            2. 2nd gives age_band wise results.
            3. 3rd gives city wise results.
    3. q1_3.sql : contains a stored procedure.
        - It takes studentId as input.
        - Syntax : Call GetStudentPerformanceSummary('S202500009');
        - Outputs performance of studdent and compares with students of similar gender, city and age-age_band.

Q2 - Temperatues and Weather related NoSQL Questions.
    - Has 2 collections - Weather and Temperatues.
    a. 1st question related to Temperatues as 3 subquestions -
        1. q2_1_1.js - gives daily avg Temperatues.
        2. q2_1_2.js - gives monthly avg Temperatues.
        3. q2_1_3.js - gives hottest and coldest city. Makes use of "$facet" to parellelize execution.
    b. 2nd Question - relates to both Temperatues and Weather
        1. q2_2_1.js - gives top 5 hottest city.
        2. q2_2_2.js - gives top 5 coldest city.
        3. q2_2_3.js - Inputs "CityName" and "Date" and predicts whether it will rain that day or not. Makes use of $lookup
        4. q2_2_4.js - Inputs "City" and outputs 7-day avg of Temperatues and rain, makes use of $lookup.
