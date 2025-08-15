DELIMITER //
CREATE PROCEDURE ListAllSubscribers()
BEGIN
    DECLARE done INT DEFAULT FALSE;
    DECLARE subscriber_name VARCHAR(100);

    DECLARE subscriber_cursor CURSOR FOR 
        SELECT SubscriberName FROM Subscribers;
    
    DECLARE CONTINUE HANDLER FOR NOT FOUND SET done = TRUE;

    OPEN subscriber_cursor;

    read_loop: LOOP
        FETCH subscriber_cursor INTO subscriber_name;
        IF done THEN
            LEAVE read_loop;
        END IF;
        
        SELECT CONCAT('Subscriber: ', subscriber_name) AS SubscriberInfo;
    END LOOP;
    CLOSE subscriber_cursor;
END //
DELIMITER ;

Call ListAllSubscribers();