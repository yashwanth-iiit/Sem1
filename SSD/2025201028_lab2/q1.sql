DROP PROCEDURE IF EXISTS ListAllSubscribers;

DELIMITER //
CREATE PROCEDURE ListAllSubscribers()
BEGIN
    DECLARE done INT DEFAULT FALSE;
    DECLARE sub_id INT;

    DECLARE subscriber_cursor CURSOR FOR 
        SELECT SubscriberID FROM Subscribers;
    
    DECLARE CONTINUE HANDLER FOR NOT FOUND SET done = TRUE;

    OPEN subscriber_cursor;

    read_loop: LOOP
        FETCH subscriber_cursor INTO sub_id;
        IF done THEN
            LEAVE read_loop;
        END IF;
        
        SELECT SubscriberName 
        FROM Subscribers
        WHERE SubscriberID = sub_id;
    END LOOP;
    CLOSE subscriber_cursor;
END //
DELIMITER ;

-- Call ListAllSubscribers();