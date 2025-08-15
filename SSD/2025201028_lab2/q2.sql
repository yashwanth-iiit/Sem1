DELIMITER //
CREATE PROCEDURE GetWatchHistoryBySubscriber(IN sub_id INT)
BEGIN
    SELECT
        S.Title AS ShowTitle,
        W.WatchTime AS WatchTime
        FROM WatchHistory W 
        INNER JOIN Shows S ON W.ShowID = S.ShowID
        WHERE W.SubscriberID = sub_id;
END //
DELIMITER ;