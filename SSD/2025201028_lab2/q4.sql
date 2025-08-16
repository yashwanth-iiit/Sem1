DROP PROCEDURE IF EXISTS SendWatchTimeReport;

DELIMITER //
CREATE PROCEDURE SendWatchTimeReport()
BEGIN
    DECLARE sub_id INT;
    DECLARE done INT DEFAULT FALSE;

    DECLARE subscriber_cursor CURSOR FOR
        SELECT DISTINCT S.SubscriberID 
        FROM Subscribers S
        INNER JOIN WatchHistory W ON W.SubscriberID = S.SubscriberID;


    DECLARE CONTINUE HANDLER FOR NOT FOUND SET done = TRUE;

    OPEN subscriber_cursor;

    read_loop : LOOP
        FETCH subscriber_cursor INTO sub_id;

        IF done THEN
            LEAVE read_loop;
        END IF;

        Call GetWatchHistoryBySubscriber(sub_id);
    END LOOP;
END//
DELIMITER ;

-- Call SendWatchTimeReport();
