DROP PROCEDURE IF EXISTS SendWatchTimeReportForAll;

DELIMITER //
CREATE PROCEDURE SendWatchTimeReportForAll()
BEGIN
    DECLARE sub_id INT;
    DECLARE done INT DEFAULT FALSE;

    DECLARE subscriber_cursor CURSOR FOR
        SELECT SubscriberID FROM Subscribers;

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

-- Call SendWatchTimeReportForAll();