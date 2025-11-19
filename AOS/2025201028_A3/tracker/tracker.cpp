#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <cstring>
#include <unistd.h>
#include <pthread.h>
#include <string>
#include <set>
#include <map>
#include <vector>
#include <ctime>
#include <fcntl.h>
#include <sstream>
#include <iostream>
#include <algorithm>

using namespace std;

struct User{
    string user_id;
    string password;
    bool isauthenticated = false;
    time_t createdTime;
    int client_socket = -1;
    string client_ip;
    int client_port;
};

struct FileInfo{
    string fileName;
    string filePath;
    size_t fileSize;
    size_t pieceSize;
    int totalPieces;
    vector<string> piece_hashes;
    string fileHash;
};

struct PeerStatus{
    string peerId;
    string ip;
    int port;
    vector<bool> bitField;
    int PieceDownloaded;
};

struct Group{
    string group_id;
    string owner_id;
    set<string> members;
    set<string> pendingRequests;
    map<string, FileInfo> files;
};

class trackerServer{
    private :
        map<string, User> users;
        map<string, Group> groups;
        pthread_mutex_t data_mutex;
        int tracker_id;
        int sync_socket = -1;
        int sync_server_socket = -1;
        string other_tracker_ip;
        int other_tracker_port;
        map<int, string> socket_to_user;
        map<string, vector<PeerStatus>> filePeers;

        void send_response(int sock, const string& res){
            string add_newline = res + "\n";
            int n = write(sock, add_newline.c_str(), add_newline.length());
            if(n < 0)
                perror("Error writing to socket");
        }

        void sync_with_other_tracker(const string& ops, const string& data){
            if(sync_socket != -1){
                string sync_msg = "SYNC:" + ops + ":" + data + "\n";
                int n = write(sync_socket, sync_msg.c_str(), sync_msg.length());
                if(n < 0){
                    cout << "Failed to sync with other tracker" << endl;
                    close(sync_socket);
                    sync_socket = -1;
                }
            }
        }

        void handle_sync_message(const string& msg){
            cout << "Recv msg : " << msg << endl;

            vector<string> tokens;
            stringstream ss(msg);
            string token;

            while(getline(ss, token, ':'))
                tokens.push_back(token);

            if(tokens.size() < 3 || tokens[0] != "SYNC"){
                cout << "Invalid sync msg" << endl;
                return;
            }

            string ops = tokens[1];

            pthread_mutex_lock(&data_mutex);

            if(ops == "CREATE_USER" && tokens.size() >= 5){
                string user_id = tokens[2];
                string password = tokens[3];
                time_t created_time = stoll(tokens[4]);

                if(users.find(user_id) == users.end()){
                    users[user_id] = {user_id, password, false, created_time, -1, "", 0};
                    cout << "Synced" << endl;
                }
            }
            else if(ops == "CREATE_GROUP" && tokens.size() >= 4){
                string group_id = tokens[2];
                string owner_id = tokens[3];

                if(groups.find(group_id) == groups.end()){
                    groups[group_id] = {group_id, owner_id, {owner_id}, {}, {}};
                    cout << "Synced" << endl;
                }
            }
            else if(ops == "JOIN_GROUP" && tokens.size() >= 4){
                string group_id = tokens[2];
                string user_id = tokens[3];

                if(groups.find(group_id) != groups.end()){
                    groups[group_id].pendingRequests.insert(user_id);
                    cout << "Synced" << endl;
                }
            }
            else if(ops == "ACCEPT_REQUEST" && tokens.size()){
                string group_id = tokens[2];
                string user_id = tokens[3];

                if(groups.find(group_id) != groups.end()){
                    groups[group_id].members.insert(user_id);
                    groups[group_id].pendingRequests.erase(user_id);
                    cout << "Synced";
                }
            }
            else if(ops == "LEAVE GROUP" && tokens.size() >= 4){
                string group_id = tokens[2];
                string user_id = tokens[3];

                if(groups.find(group_id) != groups.end()){
                    groups[group_id].members.erase(user_id);
                    cout << "Synced" << endl;
                }
            }

            pthread_mutex_unlock(&data_mutex);
        }

        void receive_file_metadata(int sock, const string& group_id, const string& file_path){
            char buffer[8192];
            int n = read(sock, buffer, sizeof(buffer)-1);
            if(n <= 0){
                send_response(sock, "Failed to receive metadata");
                return;
            }
            buffer[n] = '\0';
            string meta(buffer);

            vector<string> tokens;
            stringstream ss(meta);
            string token;
            while(getline(ss,token, ':')) tokens.push_back(token);

            cout << "Token count: " << tokens.size() << endl;
            for (size_t i = 0; i < tokens.size(); ++i)
                cout << "Token " << i << ": [" << tokens[i] << "]" << endl;

            if(tokens.size() < 7){
                send_response(sock, "Invalid metadata format");
                return;
            }

            FileInfo info;
            info.fileName = tokens[0];
            info.filePath = tokens[1];
            info.fileSize = stoull(tokens[2]);
            info.pieceSize = stoull(tokens[3]);
            info.totalPieces = stoi(tokens[4]);

            stringstream pss(tokens[5]);
            string hash;
            while(getline(pss, hash, ',')) info.piece_hashes.push_back(hash);
            info.fileHash = tokens[6];

            pthread_mutex_lock(&data_mutex);
            groups[group_id].files[info.fileHash] = info;
            pthread_mutex_unlock(&data_mutex);

            send_response(sock, "File metadata uploaded");
        }

        void upload_file(int sock, const string& group_id, const string& file_path){
            pthread_mutex_lock(&data_mutex);

            string curUser = socket_to_user[sock];

            if(!users[curUser].isauthenticated){
                send_response(sock, "Not logged in");
                pthread_mutex_unlock(&data_mutex);
                return;
            }

            if(groups.find(group_id) == groups.end()){
                send_response(sock, "Not a member of this group");
                pthread_mutex_unlock(&data_mutex);
                return;
            }

            send_response(sock, "READY_FOR_METADATA");
            pthread_mutex_unlock(&data_mutex);

            receive_file_metadata(sock, group_id, file_path);
        }

        void announce_file(int sock, const string& fileHash, int port, const vector<bool>& bitField){
            pthread_mutex_lock(&data_mutex);

            string curUser = socket_to_user[sock];

            if(!users[curUser].isauthenticated){
                send_response(sock, "Not logged in");
                pthread_mutex_unlock(&data_mutex);
                return;
            }

            struct sockaddr_in addr;
            socklen_t addr_size = sizeof(addr);
            getpeername(sock, (struct sockaddr*)&addr, &addr_size);
            string client_ip = inet_ntoa(addr.sin_addr);

            bool found = false;
            for(auto& peer : filePeers[fileHash]){
                if(peer.peerId == curUser){
                    peer.bitField = bitField;
                    peer.PieceDownloaded = count(bitField.begin(), bitField.end(), true);
                    found = true;
                    break;
                }
            }

            if(!found){
                PeerStatus peer;
                peer.peerId = curUser;
                peer.ip = client_ip;
                peer.port = port;
                peer.bitField = bitField;
                peer.PieceDownloaded = count(bitField.begin(), bitField.end(), true);
                filePeers[fileHash].push_back(peer);
            }

            send_response(sock, "ANNOUNCED");
            pthread_mutex_unlock(&data_mutex);

        }

        void get_peers(int sock, const string& fileHash) {
            pthread_mutex_lock(&data_mutex);
            
            string curUser = socket_to_user[sock];
            if (!users[curUser].isauthenticated) {
                send_response(sock, "Not logged in");
                pthread_mutex_unlock(&data_mutex);
                return;
            }
            
            // Send list of peers with their bitfields
            string response = "PEERS:";
            for (const auto& peer : filePeers[fileHash]) {
                if (peer.peerId != curUser) {
                    string bitfield_str;
                    for (bool b : peer.bitField) {
                        bitfield_str += b ? '1' : '0';
                    }
                    response += peer.ip + "," + 
                            to_string(peer.port) + "," + 
                            bitfield_str + ";";
                }
            }
            
            send_response(sock, response);
            pthread_mutex_unlock(&data_mutex);
        }

        void list_files(int sock, const string& group_id) {
            pthread_mutex_lock(&data_mutex);
            
            string curUser = socket_to_user[sock];
            if (!users[curUser].isauthenticated) {
                send_response(sock, "Not logged in");
                pthread_mutex_unlock(&data_mutex);
                return;
            }
            
            if (groups.find(group_id) == groups.end()) {
                send_response(sock, "Group not found");
                pthread_mutex_unlock(&data_mutex);
                return;
            }
            
            string response = "FILES:\n";
            for (const auto& f : groups[group_id].files) {
                response += f.second.fileName + " " + to_string(f.second.fileSize) + 
                        " " + to_string(f.second.totalPieces) + "\n";
            }
            
            send_response(sock, response);
            pthread_mutex_unlock(&data_mutex);
        }

        void get_metadata(int sock, const string& group_id, const string& file_Name){
            bool found = false;

            pthread_mutex_lock(&data_mutex);

            if(groups.find(group_id) != groups.end()) {
                Group& group = groups[group_id];
                for(auto& [file_hash, info] : group.files){
                    if(info.fileName == file_Name){
                        string meta = info.fileName + ":" + info.filePath + ":" + to_string(info.fileSize) + ":" +
                                        to_string(info.pieceSize) + ":" + to_string(info.totalPieces) + ":";

                        for(size_t i = 0; i < info.piece_hashes.size(); ++i){
                            meta += info.piece_hashes[i];
                            if(i != info.piece_hashes.size() - 1)
                                meta += ",";
                        }
                        meta += ":" + info.fileHash;

                        send_response(sock, meta);
                        found = true;
                        break;
                    }
                }
            }

            pthread_mutex_unlock(&data_mutex);

            if(!found){
                send_response(sock, "File not found");
            }
        }
        
    public :
        trackerServer(int id):tracker_id(id){
            pthread_mutex_init(&data_mutex, NULL);
        }

        ~trackerServer(){
            pthread_mutex_destroy(&data_mutex);
            if(sync_socket != -1){
                close(sync_socket);
            }

            if(sync_server_socket != -1){
                close(sync_server_socket);
            }
        }

        void load_info(const string& filename, string& my_ip, int& my_port){
            int fd = open(filename.c_str(), O_RDONLY);
            if(fd == -1){
                perror("Failed to open tracker_info file");
                return;
            }

            char buf[256];
            ssize_t n = read(fd, buf, sizeof(buf)-1);
            if(n <= 0){
                perror("Failed to read tracker_info file");
                close(fd);
                return;
            }
            buf[n] = '\0';
            close(fd);

            int line_num = 0;
            char *saveptr;
            char *line = strtok_r(buf, "\n", &saveptr);

            while(line && line_num < 2){
                char ip[256];
                int port = 0;

                if(sscanf(line, "%255s %d", ip, &port) == 2){
                    if(line_num != tracker_id - 1){
                        other_tracker_ip = ip;
                        other_tracker_port = port;
                    }
                    else{
                        my_ip = ip;
                        my_port = port;
                    }
                }

                line = strtok_r(NULL, "\n", &saveptr);
                line_num++;
            }

        }

        void start_sync_server(int port){
            sync_server_socket = socket(AF_INET, SOCK_STREAM, 0);
            if(sync_server_socket < 0){
                perror("Error : in creating sync server socket");
                return;
            }

            int opt = 1;
            setsockopt(sync_server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

            struct sockaddr_in sync_addr;
            memset(&sync_addr, 0, sizeof(sync_addr));
            sync_addr.sin_family = AF_INET;
            sync_addr.sin_addr.s_addr = INADDR_ANY;
            sync_addr.sin_port = htons(port + 1000);

            if(bind(sync_server_socket, (struct sockaddr*)&sync_addr, sizeof(sync_addr)) < 0){
                perror("Error : failed to bind sync server socket");
                close(sync_server_socket);
                sync_server_socket = -1;
                return;
            }

            listen(sync_server_socket, 1);
            
            pthread_t sync_thread;
            pthread_create(&sync_thread, NULL, sync_server_thread, this);
            pthread_detach(sync_thread);
        }

        static void* sync_server_thread(void* arg){
            trackerServer* server = (trackerServer*)arg;

            while(true){
                struct sockaddr_in cli_addr;
                socklen_t clientlen = sizeof(cli_addr);
                int sync_client = accept(server->sync_server_socket, (struct sockaddr*)&cli_addr, &clientlen);

                if(sync_client < 0){
                    perror("Error : in sync");
                    continue;
                }
                cout << "Sync est" << endl;

                char buffer[1024];
                int n;
                while((n = read(sync_client, buffer, sizeof(buffer)-1)) > 0){
                    buffer[n] = '\0';
                    string msg(buffer);

                    while(!msg.empty() && msg.back() == '\n')
                        msg.pop_back();
                    
                    server->handle_sync_message(msg);
                }

                close(sync_client);
                cout << "Sync connection closed" << endl;
            }

            return NULL;
        }
        
        void connect_to_other_tracker(){
            sync_socket = socket(AF_INET, SOCK_STREAM, 0);
            if(sync_socket >= 0){
                struct sockaddr_in other_addr;
                memset(&other_addr, 0, sizeof(other_addr));
                other_addr.sin_family = AF_INET;
                other_addr.sin_port = htons(other_tracker_port + 1000);
                inet_pton(AF_INET, other_tracker_ip.c_str(), &other_addr.sin_addr);

                if(connect(sync_socket, (struct sockaddr*)&other_addr, sizeof(other_addr)) < 0){
                    close(sync_socket);
                    sync_socket = -1;
                }
            }
        }

        static void* retry_sync_connection(void* arg){
            trackerServer* server = (trackerServer*)arg;
            while(true){
                sleep(5);
                if(server->sync_socket == -1){
                    server->connect_to_other_tracker();
                }
            }
        }

        void create_user(int sock, const string& user_id, const string& password){
            pthread_mutex_lock(&data_mutex);

            if(users.find(user_id) != users.end()){
                send_response(sock, "User already exists");
            }
            else{
                time_t now = time(nullptr);
                users[user_id] = {user_id, password, false, now, -1, "", 0};
                string msg = "User created successfully";
                send_response(sock, msg);

                string sync_data = user_id + ":" + password + ":" + to_string(now);
                sync_with_other_tracker("CREATE_USER", sync_data);
            }

            pthread_mutex_unlock(&data_mutex);
        }

        void login(int sock, const string& user_id, const string& password){
            pthread_mutex_lock(&data_mutex);

            if(users.find(user_id) == users.end() || users[user_id].password != password){
                string msg = "Wrong userId/Password";
                send_response(sock, msg);
            }
            else{
                users[user_id].isauthenticated = true;
                users[user_id].client_socket = sock;
                socket_to_user[sock] = user_id;
                string msg = "User Logged in";
                send_response(sock, msg);
            }

            pthread_mutex_unlock(&data_mutex);
        }

        void create_group(int sock, const string& group_id){
            pthread_mutex_lock(&data_mutex);
            
            string curUser = socket_to_user[sock];
            if(curUser.empty() || !users[curUser].isauthenticated){
                string msg = "User not Logged in";
                send_response(sock, msg);
            }
            else{
                if(groups.find(group_id) != groups.end()){
                    string msg = "group_id already exists";
                    send_response(sock, msg);
                }
                else{
                    time_t now = time(nullptr);
                    groups[group_id] = {group_id, curUser, {curUser}, {}, {}};
                    string msg = "group created successfully";
                    send_response(sock, msg);

                    string sync_data = group_id + ":" + curUser;
                    sync_with_other_tracker("CREATE_GROUP", sync_data);
                }
            }

            pthread_mutex_unlock(&data_mutex);
        }

        void join_group(int sock, const string& group_id){
            pthread_mutex_lock(&data_mutex);

            string curUser = socket_to_user[sock];
            if(curUser.empty() || !users[curUser].isauthenticated){
                string msg = "User not Logged in";
                send_response(sock, msg);
            }
            else{
                if(groups.find(group_id) == groups.end()){
                    string msg = "Group does not exist";
                    send_response(sock, msg);
                }
                else if(groups[group_id].members.count(curUser)){
                    string msg = "User already in the group";
                    send_response(sock, msg);
                }
                else{
                    groups[group_id].pendingRequests.insert(curUser);
                    string msg = "Request sent to owner, if accepted you'll be added to the group";
                    send_response(sock, msg);
                    
                    string sync_data = group_id + ":" + curUser;
                    sync_with_other_tracker("JOIN_GROUP", sync_data);
                }
            }

            pthread_mutex_unlock(&data_mutex);
        }

        void leave_group(int sock, const string& group_id){
            pthread_mutex_lock(&data_mutex);

            string curUser = socket_to_user[sock];
            if(curUser.empty() || !users[curUser].isauthenticated){
                string msg = "User not Logged in";
                send_response(sock, msg);
            }
            else{
                if(groups.find(group_id) == groups.end()){
                    string msg = "Group does not exist";
                    send_response(sock, msg);
                }
                else{
                    if(!groups[group_id].members.count(curUser)){
                        string msg = "User not part of given groupID";
                        send_response(sock, msg);
                    }
                    else{
                        groups[group_id].members.erase(curUser);
                        string msg = "User exited from the group";
                        send_response(sock, msg);
                        
                        string sync_data = group_id + ":" + curUser;
                        sync_with_other_tracker("LEAVE_GROUP", sync_data);
                    }
                }
            }

            pthread_mutex_unlock(&data_mutex);
        }

        void list_groups(int sock){
            pthread_mutex_lock(&data_mutex);

            string curUser = socket_to_user[sock];
            if(curUser.empty() || !users[curUser].isauthenticated){
                string msg = "User not Logged in";
                send_response(sock, msg);
            }
            else{
                string msg = "Groups : \n";
                for(auto& x : groups){
                    msg += (x.first + "\n");
                }
                send_response(sock, msg);
            }

            pthread_mutex_unlock(&data_mutex);
        }

        void list_requests(int sock , const string& group_id){
            pthread_mutex_lock(&data_mutex);

            string curUser = socket_to_user[sock];
            if(curUser.empty() || !users[curUser].isauthenticated){
                string msg = "User not Logged in";
                send_response(sock, msg);
            }
            else{
                if(groups.find(group_id) == groups.end()){
                    string msg = "No such group exists";
                    send_response(sock, msg);
                }
                else{
                    if(groups[group_id].owner_id != curUser){
                        string msg = "Only Owner can view requests. Bye!!!";
                        send_response(sock, msg);
                    }
                    else{
                        string msg = "Pending requests : \n";
                        for(auto& x : groups[group_id].pendingRequests){
                            msg += x + "\n";
                        }
                        send_response(sock, msg);
                    }
                }
            }

            pthread_mutex_unlock(&data_mutex);
        }

        void accept_request(int sock, const string& group_id, const string& user_id){
            pthread_mutex_lock(&data_mutex);

            string curUser = socket_to_user[sock];
            if(curUser.empty() || !users[curUser].isauthenticated){
                string msg = "User not Logged in";
                send_response(sock, msg);
            }
            else{
                if(groups.find(group_id) == groups.end()){
                    string msg = "No such group exists";
                    send_response(sock, msg);
                }
                else{
                    if(groups[group_id].owner_id != curUser){
                        string msg = "Only Owner can accept requests. Bye!!!";
                        send_response(sock, msg);
                    }
                    else if(!groups[group_id].pendingRequests.count(user_id)){
                        string msg = "No pending requests from this user";
                        send_response(sock, msg);
                    }
                    else{
                        groups[group_id].members.insert(user_id);
                        groups[group_id].pendingRequests.erase(user_id);
                        string msg = "User added to the group";
                        send_response(sock, msg);

                        string sync_data = group_id + ":" + user_id;
                        sync_with_other_tracker("ACCEPT_REQUEST", sync_data);
                    }
                }
            }

            pthread_mutex_unlock(&data_mutex);
        }

        void logout(int sock){
            pthread_mutex_lock(&data_mutex);

            string curUser = socket_to_user[sock];
            if(!curUser.empty()){
                users[curUser].isauthenticated = false;
                users[curUser].client_socket = -1;
                socket_to_user.erase(sock);
                string msg = "User logged out";
                send_response(sock, msg);
            }

            pthread_mutex_unlock(&data_mutex);
        }

        void what_cmd(int sock, const string& cmd){
            vector<string> tokens;
            stringstream ss(cmd);
            string token;
            
            while(ss >> token){
                tokens.push_back(token);
            }

            if(tokens.empty()) return;

            if(tokens[0] == "create_user" && tokens.size() == 3)
                create_user(sock, tokens[1], tokens[2]);
            else if (tokens[0] == "login" && tokens.size() == 3)
                login(sock, tokens[1], tokens[2]);
            else if (tokens[0] == "create_group" && tokens.size() == 2)
                create_group(sock, tokens[1]);
            else if (tokens[0] == "join_group" && tokens.size() == 2)
                join_group(sock, tokens[1]);
            else if (tokens[0] == "leave_group" && tokens.size() == 2)
                leave_group(sock, tokens[1]);
            else if (tokens[0] == "list_groups" && tokens.size() == 1)
                list_groups(sock);
            else if (tokens[0] == "list_requests" && tokens.size() == 2)
                list_requests(sock, tokens[1]);
            else if (tokens[0] == "accept_request" && tokens.size() == 3)
                accept_request(sock, tokens[1], tokens[2]);
            else if (tokens[0] == "logout" && tokens.size() == 1)
                logout(sock);
            else if (tokens[0] == "upload_file" && tokens.size() == 3)
                upload_file(sock, tokens[1], tokens[2]);
            else if (tokens[0] == "announce" && tokens.size() == 4){
                vector<bool> bitField;
                for(char c : tokens[3]){
                    if(c == '0') bitField.push_back(false);
                    else if(c == '1') bitField.push_back(true);
                }
                announce_file(sock, tokens[1], atoi(tokens[2].c_str()), bitField);
            }
            else if (tokens[0] == "get_peers" && tokens.size() == 2)
                get_peers(sock, tokens[1]);
            else if (tokens[0] == "list_files" && tokens.size() == 2)
                list_files(sock, tokens[1]);
            else if(tokens[0] == "get_metadata" && tokens.size() == 3)
                get_metadata(sock, tokens[1], tokens[2]);
            else
                send_response(sock, "Invalid command");
        }

        void cleanup(int sock){
            pthread_mutex_lock(&data_mutex);
            string user_id = socket_to_user[sock];
            if(!user_id.empty()){
                users[user_id].isauthenticated = false;
                users[user_id].client_socket = -1;
                socket_to_user.erase(sock);
            }
            pthread_mutex_unlock(&data_mutex);
        }
};


struct ThreadData
{
    trackerServer* server;
    int socket;
};

void error(char* msg){
    perror(msg);
    exit(1);
}

void* handle_client(void* arg){
    ThreadData* data = (ThreadData*)arg;
    trackerServer* server = data->server;
    int sock = data->socket;
    
    int n;
    char buffer[1024];
    
    while(( n = read(sock, buffer, sizeof(buffer)-1)) > 0){
        buffer[n] = '\0';
        string cmd(buffer);

        if(!cmd.empty() && cmd.back() == '\n')
            cmd.pop_back();
        
        server->what_cmd(sock, cmd);
        memset(buffer, 0, sizeof(buffer));
    }

    server->cleanup(sock);
    close(sock);
    delete data;
    return NULL;

}

int main(int argc, char* argv[]){
    if(argc < 3){
        fprintf(stderr, "Correct Usage : %s <tracker_info_file> <tracker_number>\n", argv[0]);
        exit(1);
    }


    string tracker_info_file = argv[1];
    int tracker_number = atoi(argv[2]);

    trackerServer server(tracker_number);

    string my_ip;
    int portno = 0;
    server.load_info(tracker_info_file, my_ip, portno);

    

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0) 
        error("Err : opening socket");

    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in serv_addr;
    memset((char*) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);

    if(my_ip == "127.0.0.1" || my_ip == "localhost")
        serv_addr.sin_addr.s_addr = INADDR_ANY;
    else
        if(inet_pton(AF_INET, my_ip.c_str(), &serv_addr.sin_addr) <= 0){
            fprintf(stderr, "Invalid IP address %s", my_ip.c_str());
            exit(1);
        }

    if(bind(sockfd, (struct sockaddr*)& serv_addr, sizeof(serv_addr)) < 0)
        error("Err : on binding socket");
    
    listen(sockfd, 5);
    printf("Tracker %d listening on %s:%d", tracker_number, my_ip, portno);

    
    server.start_sync_server(portno);

    server.connect_to_other_tracker();
    pthread_t retry_thread;
    pthread_create(&retry_thread, NULL, trackerServer::retry_sync_connection, &server);
    pthread_detach(retry_thread);


    while(1){
        struct sockaddr_in cli_addr;
        socklen_t clientlen = sizeof(cli_addr);
        int newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &clientlen);

        if(newsockfd < 0)
            error("Err : opening socket ");

        ThreadData* thread_data = new ThreadData;
        thread_data->server = &server;
        thread_data->socket = newsockfd;

        pthread_t tid;
        pthread_create(&tid, NULL, handle_client, (void *)thread_data);
        pthread_detach(tid);

    }
    close(sockfd);

    return 0;

}