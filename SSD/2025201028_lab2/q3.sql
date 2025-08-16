DROP PROCEDURE IF EXISTS AddSubscriberIfNotExists;

DELIMITER //
CREATE PROCEDURE AddSubscriberIfNotExists(IN subName VARCHAR(100))
BEGIN
    DECLARE userCount INT DEFAULT 0;
    DECLARE sub_ID INT;

    SELECT COUNT(*) FROM Subscribers WHERE SubscriberName = subName INTO userCount;

    IF userCount = 0 THEN
        SELECT COALESCE(MAX(SubscriberID), 0)+1 FROM Subscribers INTO sub_ID; 
        Insert INTO Subscribers (SubscriberID, SubscriberName, SubscriptionDate) VALUES (sub_ID, subName, CURDATE());
    END IF;
END //
DELIMITER ;

-- Call AddSubscriberIfNotExists('SomeName');