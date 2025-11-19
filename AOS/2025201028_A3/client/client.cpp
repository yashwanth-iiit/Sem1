#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <cstring>
#include <unistd.h>
#include <string>
#include <iostream>
#include <vector>
#include <sstream>
#include <openssl/sha.h>
#include <iomanip>
#include <fstream>
#include <thread>
#include <mutex>
#include <map>
#include <arpa/inet.h>

using namespace std;

map<string, string> file_hash_to_path;
map<string, vector<string>> file_hash_to_piece_hashes;

string sha1_hex(const vector<char>& data){
    unsigned char hash[SHA_DIGEST_LENGTH];
    SHA1(reinterpret_cast<const unsigned char*>(data.data()), data.size(), hash);
    stringstream ss;
    for(int i = 0; i < SHA_DIGEST_LENGTH; i++)
        ss << hex << setw(2) << setfill('0') << (int)hash[i];
    return ss.str();
}

void handle_peer(int peer_sock){
    char buffer[8192];
    int n = read(peer_sock, buffer, sizeof(buffer)-1);
    if(n <= 0){
        close(peer_sock);
        return;
    }
    buffer[n] = '\0';
    string req(buffer);

    istringstream iss(req);
    string cmd, file_hash;
    int piece_index;
    iss >> cmd >> file_hash >> piece_index;

    if(cmd == "GET_PIECE"){
        if(file_hash_to_piece_hashes.find(file_hash) == file_hash_to_piece_hashes.end()){
            string resp = "ERROR File not found";
            write(peer_sock, resp.c_str(), resp.length());
            close(peer_sock);
            return;
        }

        vector<string>& piece_hashes = file_hash_to_piece_hashes[file_hash];
        if(piece_index < 0 || piece_index >= piece_hashes.size()){
            string resp = "ERROR Invalid piece index";
            write(peer_sock, resp.c_str(), resp.length());
            close(peer_sock);
            return;
        }

        string file_path = file_hash_to_path[file_hash];
        string piece_hash = piece_hashes[piece_index];
        ifstream file(file_path, ios::binary);
        if(!file){
            string resp = "File not found";
            write(peer_sock, resp.c_str(), resp.length());
            close(peer_sock);
            return;
        }

        size_t piece_size = 512 * 1024;
        file.seekg(piece_index * piece_size, ios::beg);
        vector<char> piece_data(piece_size);
        file.read(piece_data.data(), piece_size);
        size_t bytesRead = file.gcount();
        // After reading the piece from file
        cout << "Serving piece " << piece_index << " size " << bytesRead << " hash " << sha1_hex(piece_data) << endl;
        write(peer_sock, piece_data.data(), bytesRead);
        file.close();
    }
    close(peer_sock);
}

void start_peer_server(int port){
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    bind(server_sock, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_sock, 5);

    cout << "Peer server listening on port " << port << endl;

    while(true){
        int peer_sock = accept(server_sock, NULL, NULL);
        if(peer_sock < 0){
            perror("Error accepting connection");
            continue;
        }
        thread(handle_peer, peer_sock).detach();
    }
}

void error(char* msg){
    perror(msg);
    exit(1);
}



int main(int argc, char* argv[]){
    int sockfd, portno, n, peer_port;
    struct sockaddr_in serv_addr;
    struct hostent *server;
    
    char buffer[8192];
    if(argc < 4){
        fprintf(stderr, "usage %s <tracker_ip> <tracker_port> <peer_port>\n", argv[0]);
        exit(0);
    }

    portno = atoi(argv[2]);
    
    peer_port = atoi(argv[3]);
    thread(start_peer_server, peer_port).detach();

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0)
        error("Err : opening socket");
    
    server = gethostbyname(argv[1]);
    if(server == nullptr){
        fprintf(stderr, "Err: no such host\n");
        exit(0);
    }

    memset((char*)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    memcpy((char*)&serv_addr.sin_addr.s_addr, (char*)server->h_addr, server->h_length);
    serv_addr.sin_port = htons(portno);

    if(connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("Err: connecting to server");

    printf("Connected to tracker\n");
    printf("Available commands:\n");
    printf("1. create_user <user_id> <password>\n");
    printf("2. login <user_id> <password>\n");
    printf("3. create_group <group_id>\n");
    printf("4. join_group <group_id>\n");
    printf("5. leave_group <group_id>\n");
    printf("6. list_groups\n");
    printf("7. list_requests <group_id>\n");
    printf("8. accept_request <group_id> <user_id>\n");
    printf("9. logout\n");
    printf("10. quit (to exit)\n\n");

    while(true){
        string cmd;
        
        printf("Enter Command > ");
        getline(cin, cmd);
        
        if(cmd == "quit")
            break;

        if(cmd.rfind("download_file",0) == 0){
            istringstream iss(cmd);
            string temp, group_id, file_Name, destination_path;
            iss >> temp >> group_id >> file_Name >> destination_path;

            //Get Metadata from tracker
            string get_metadata = "get_metadata " + group_id + " " + file_Name;
            cout << "get_metadata cmd: " << get_metadata << endl;
            n = write(sockfd, get_metadata.c_str(), get_metadata.length());
            if(n < 0) error("Err: writing get_metadata");
            memset(buffer,0,sizeof(buffer));
            n = read(sockfd, buffer, sizeof(buffer)-1);
            if(n < 0) error("Err: reading get_metadata");
            buffer[n] = '\0';
            string metadata_response(buffer);
            cout << "Metadata: " << metadata_response << endl;

            vector<string> tokens;
            stringstream ss(metadata_response);
            string item;
            while(getline(ss, item, ':')) {
                tokens.push_back(item);
            }
            if(tokens.size() != 7){
                cout << "Invalid metadata format" << endl;
                continue;
            }

            string fileName = tokens[0];
            string filePath = tokens[1];
            size_t fileSize = stoull(tokens[2]);
            size_t pieceSize = stoull(tokens[3]);
            int totalPieces = stoi(tokens[4]);
            vector<string> piece_hashes;
            stringstream ph_ss(tokens[5]);
            string ph;
            while(getline(ph_ss, ph, ',')){
                piece_hashes.push_back(ph);
            }
            string fileHash = tokens[6];

            //file_hash_to_path[fileHash] = destination_path;
            file_hash_to_piece_hashes[fileHash] = piece_hashes;

            //Get peers from tracker
            string get_peers_cmd = "get_peers " + fileHash;
            n = write(sockfd, get_peers_cmd.c_str(), get_peers_cmd.length());
            if(n < 0) error("Err: writing get_peers");
            memset(buffer,0,sizeof(buffer));
            n = read(sockfd, buffer, sizeof(buffer)-1);
            if(n < 0) error("Err: reading get_peers");
            buffer[n] = '\0';
            string peers_response(buffer);
            cout << "Peers: " << peers_response << endl;

            //Parsing peers
            vector<tuple<string, int, string>> peers; // ip, port, bitfield
            stringstream peers_ss(peers_response);
            string peer_info;
            while(getline(peers_ss, peer_info, ';')){
                if(peer_info.empty()) continue;
                if(peer_info.find("PEERS") == 0)
                    peer_info = peer_info.substr(6);
                stringstream pi_ss(peer_info);
                string ip, port_str, bitfield;
                getline(pi_ss, ip, ',');
                getline(pi_ss, port_str, ',');
                getline(pi_ss, bitfield, ',');
                if(!ip.empty() && !port_str.empty() && !bitfield.empty()){
                    peers.emplace_back(ip, stoi(port_str), bitfield);
                }
            }
            if(peers.empty()){
                cout << "No peers available for this file" << endl;
                continue;
            }

            //Download pieces from peers
            vector<vector<char>> pieces_data(totalPieces);
            vector<bool> piece_downloaded(totalPieces, false);

            for(int idx = 0; idx < totalPieces; idx++){
                bool found = false;
                for(auto& [ip, port, bitfield] : peers){
                    if(idx < bitfield.size() && bitfield[idx] == '1'){
                        //Connect to peer and request piece
                        int peer_sock = socket(AF_INET, SOCK_STREAM, 0);
                        if(peer_sock < 0) continue;
                        
                        struct sockaddr_in peer_addr;
                        memset(&peer_addr, 0, sizeof(peer_addr));
                        peer_addr.sin_family = AF_INET;
                        peer_addr.sin_port = htons(port);
                        inet_pton(AF_INET, ip.c_str(), &peer_addr.sin_addr);

                        if(connect(peer_sock, (struct sockaddr*)&peer_addr, sizeof(peer_addr)) < 0){
                            close(peer_sock);
                            continue;
                        }

                        //Request piece
                        string get_piece_cmd = "GET_PIECE " + fileHash + " " + to_string(idx) + "\n";
                        n = write(peer_sock, get_piece_cmd.c_str(), get_piece_cmd.length());
                        if(n < 0){
                            close(peer_sock);
                            continue;
                        }

                        vector<char> piece_buffer;
                        piece_buffer.reserve(pieceSize);
                        size_t total_received = 0;
                        size_t expected_size = (idx == totalPieces - 1) ? (fileSize - idx * pieceSize) : pieceSize;

                        while(total_received < expected_size){
                            char temp_buffer[8192];
                            n = read(peer_sock, temp_buffer, min((size_t)8192, expected_size - total_received));
                            if(n <= 0) break;
                            piece_buffer.insert(piece_buffer.end(), temp_buffer, temp_buffer + n);
                            total_received += n;
                        }

                        if(total_received != expected_size){
                            cout << "Failed to receive complete piece " << idx << " (got " << total_received << " bytes, expected " << expected_size << ")" << endl;
                            close(peer_sock);
                            continue;
                        }


                        string received_hash = sha1_hex(piece_buffer);
                        cout << "Received piece " << idx << " size " << n << " hash " << received_hash << " expected " << piece_hashes[idx] << endl;
                        if(received_hash == piece_hashes[idx]){
                            pieces_data[idx] = piece_buffer;
                            piece_downloaded[idx] = true;
                            found = true;
                            cout << "Downloaded piece " << idx << " from " << ip << ":" << port << endl;
                        }
                        else{
                            cout << "Hash mismatch for piece " << idx << " from " << ip << ":" << port << endl;
                        }
                        close(peer_sock);
                    }
                }
                if(!found)
                    cout << "Failed to download piece " << idx << endl;
            }

            //Check if all pieces downloaded
            ofstream outFile(destination_path, ios::binary);
            for(int idx=0; idx < totalPieces; idx++){
                if(piece_downloaded[idx]){
                    outFile.write(pieces_data[idx].data(), pieces_data[idx].size());
                }
                else{
                    cout << "Missing piece " << idx << ", download incomplete." << endl;
                }
            }
            outFile.close();
            cout << "File downloaded to " << destination_path << endl;
            continue;
        }
        
        n = write(sockfd, cmd.c_str(), cmd.length());
        if(n < 0)
            error("Err: writing to socket");
        
        memset(buffer,0,sizeof(buffer));
        
        n = read(sockfd, buffer, sizeof(buffer)-1);
        if(n < 0)
            error("Err: reading from socket");
        if(n == 0){
            printf("Connection closed by tracker\n");
            break;
        }
        buffer[n] = '\0';
        printf("%s\n", buffer);

        if(strncmp(buffer, "READY_FOR_METADATA", 18) == 0){
            istringstream iss(cmd);
            string temp, group_id, file_path;
            iss >> temp >> group_id >> file_path;

            ifstream file(file_path, ios::binary | ios::ate);
            if(!file){
                cout << "File not Found" << endl;
                continue;
            }
            size_t fileSize = file.tellg();
            file.seekg(0, ios::beg);

            size_t pieceSize = 512 * 1024;
            int totalPieces = (fileSize + pieceSize - 1) / pieceSize;
            vector<string> piece_hashes;
            vector<char> buffer_pieces(pieceSize);
            vector<char> all_data;
            all_data.reserve(fileSize);

            for(int i=0; i < totalPieces; i++){
                size_t toRead = min(pieceSize, fileSize - i * pieceSize);
                file.read(buffer_pieces.data(), toRead);
                vector<char> piece(buffer_pieces.begin(), buffer_pieces.begin() + toRead);
                string piece_hash = sha1_hex(piece);
                piece_hashes.push_back(piece_hash);
                all_data.insert(all_data.end(), piece.begin(), piece.end());
            }
            file.close();

            string fileHash = sha1_hex(all_data);

            stringstream meta_ss;
            string fileName = file_path.substr(file_path.find_last_of("/\\") + 1);
            meta_ss << fileName << ":" << file_path << ":" << fileSize << ":"
                    << pieceSize << ":" << totalPieces << ":";
            for(size_t i = 0; i < piece_hashes.size(); i++){
                meta_ss << piece_hashes[i];
                if(i != piece_hashes.size() - 1)
                    meta_ss << ",";

            }
            meta_ss << ":" << fileHash;
            string metadata = meta_ss.str();

            cout << "Sending Metadata: " << metadata << endl;

            n = write(sockfd, metadata.c_str(), metadata.length());
            if(n < 0)
                error("Err: sending metadata");
            
            memset(buffer,0,sizeof(buffer));
            n = read(sockfd, buffer, sizeof(buffer)-1);
            if(n < 0)
                error("Err: reading response after metadata");
            buffer[n] = '\0';
            printf("%s\n", buffer);

            if(strncmp(buffer, "File metadata uploaded", 21) == 0){
                file_hash_to_path[fileHash] = file_path;
                file_hash_to_piece_hashes[fileHash] = piece_hashes;

                string bitfield(totalPieces, '1');
                string announce_cmd = "announce " + fileHash + " " + to_string(peer_port) + " " + bitfield;
                n = write(sockfd, announce_cmd.c_str(), announce_cmd.length());
                if(n < 0)
                    error("Err: sending announce command");
                memset(buffer,0,sizeof(buffer));
                n = read(sockfd, buffer, sizeof(buffer)-1);
                if(n < 0)
                    error("Err: reading response after announce");
                buffer[n] = '\0';
                printf("%s\n", buffer);
            }
        }
        
    }
    
    close(sockfd);

    return 0;
}