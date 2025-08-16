DROP PROCEDURE IF EXISTS GetWatchHistoryBySubscriber;

DELIMITER //
CREATE PROCEDURE GetWatchHistoryBySubscriber(IN sub_id INT)
BEGIN
    SELECT
        Sub.SubscriberName, S.Title, W.WatchTime
        FROM WatchHistory W 
        INNER JOIN Shows S ON W.ShowID = S.ShowID
        INNER JOIN Subscribers Sub ON W.SubscriberID = Sub.SubscriberID
        WHERE W.SubscriberID = sub_id;
END //
DELIMITER ;

-- Call GetWatchHistoryBySubscriber(id);