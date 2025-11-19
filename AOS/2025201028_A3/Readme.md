**Peer-to-Peer File distribution system**

**System Description**
1. users to form groups and share files within that group
2. tracker servers - maintain meta data - users, groups and file locations
3. Users must authenticate themselves, join or create groups, and then share files
4. implement => concurrent downloads.where multiple pieces can be downloaded simultaneouly, implement integrity checking
5. Two trackers - provide redundancy, maintain consistent information. When one tracker receives update about users, groups or shared files - must be synchronized with other trackers.

**System Components**
1. Tracker system - 2 - synchronized;
    - handles user registration, authentication, manage group memberships and permissions, 
        store metadata about shared files their locations and integrity hashes, provide peer discovery services

2. Client System -
    - handle user authentication and session mgmt
    - provide interface for grp creation and mgmt
    - provide interfaces for group creation and mgmt
    - manage file upload, download ops, coordinate with multiple peers for parallel download, local file piece info
    - leecher/seeder

**Technical requirements**
1. File mgmt    - 512KB
                - Each piece and complete file must have SHA1 hash verification and ensure integrity
                - large files
                - immediately verified

2. Network communication
                - TCP sockets
                - 3 types of communication
                    1. Tracker-client - User mgmt and metadata exchange
                    2. client-client - direct file transfer
                    3. tracker-to-tracker - synchronization
                - Must handle partial msg transmission, network failures and provide error codes and status msgs

3. Concurrency and Performance
                - multiple simultaneous download per client

**Core Funcitonalities**
1. User and group mgmt
                - create_user
                - login
                - create_group
                - join_group
                - leave_group
                - list_groups
                - list_requests
                - accept_requests
                - logout
2. File Ops
                - upload_file
                - list_files
                - download_file
                - show_downloads
                - stop_share
3. System execution
                - ./tracker tracker_info.txt tracker_no
                - ./client <ip>:<port> tracker_info.txt

**Implementation strategy**
1. Meta data -
    - User :
    ```bash
        struct User{
            string user_id;
            string password;
            bool isauthenticated = false;
            time_t createdTime;
            int client_socket = -1;
            string client_ip;
            int client_port;
        };
    ```
    - Group :
    ```bash
        struct Group{
            string group_id;
            string owner_id;
            set<string> members;
            set<string> pendingRequests;
            map<string, FileInfo> files;
        };
    ```
    - FileInfo : Not decided yet;
2. Usage of multithreading for initiating new connection - using Pthread_t;
3. Achieving synchronisation by **lock** mechanism provided by
    - **pthread_mutex_lock(&data_mutex)**
    - **pthread_mutex_unlock(&data_mutex)**
4. As soon as any Insertion/updation/deletion ops is done - SYNC message is sent to other tracker to achieve synchronization.

**Execution of code**
``` bash
#Directory Structure
.
├── client.cpp
├── Readme.md
├── tracker.cpp
└── tracker_info.txt

#Compiling tracker and code
g++ -pthread -o tracker tracker.cpp 
g++ -o client client.cpp

#To Start Trackers
./tracker tracker_file_info 1
./tracker tracker_file_info 2

#To start client
./client 127.0.0.1 8080
./client 127.0.0.1 8081
```
