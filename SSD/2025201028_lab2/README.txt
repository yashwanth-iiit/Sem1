SQL scripts for stored Procedure

1. ListAllSubscribers - 
    - USAGE : Call ListAllSubscribers();
    - Uses Cursors to fetch the SubscriberIDs and lists names based on it.

2. GetWatchHistoryBySubscriber(id) - 
    - USAGE : Call GetWatchHistoryBySubscriber(id);
    - Displays SubscriberName, ShowTitle and Watchtime
    - Makes use of INNER JOINS

3. AddSubscriberIfNotExists(Name) -
    - USAGE : Call AddSubscriberIfNotExists('Bob');
    - Adds users if based on count;
    - Makes use of COALESCE() stmt to insert ID into primary key;

4. SendWatchTimeReport -
    - USAGE : Call SendWatchTimeReport();
    - Makes use of Cursors to fetch Subscriber ID
    - Makes use of INNER JOINS to search for user with atleast one watch GetWatchHistoryBySubscriber

5. SendWatchTimeReportForAll -
    - USAGE : Call SendWatchTimeReportForAll();
    - Same as previous, but displays all users, whether watched or didn't watch a show.

GIT repo - https://github.com/yashwanth-iiit/SSDLabs.git