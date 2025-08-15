DELIMITER //
CREATE PROCEDURE AddSubscriberIfNotExists(IN subName VARCHAR(100))
BEGIN
    DECLARE UserCount INT DEFAULT 0;

    -- Check if the subscriber already exists
    SELECT COUNT(*) FROM Subscribers WHERE SubscriberName = subName INTO UserCount;

    -- If the subscriber does not exist, insert a new record
    IF UserCount = 0 THEN
        Insert INTO Subscribers (SubscriberName) VALUES (subName);
    END IF;
END //
DELIMITER ;