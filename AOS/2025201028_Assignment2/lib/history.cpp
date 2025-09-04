#include <iostream>
#include <fcntl.h>
#include <string>
#include "generic.h"

using namespace std;


void loadHistory(){
    char* homedir = getenv("HOME");
    char path[512];
    snprintf(path, sizeof(path), "%s/history.txt", homedir);

    int fd = open(path, O_RDONLY);
    if(fd < 0) return;

    char buf[1024];
    string line;
    ssize_t n;
    while((n = read(fd, buf, sizeof(buf)))>0){
        for(ssize_t i=0; i<n;i++){
            if(buf[i] == '\n'){
                if(!line.empty())
                    history.memory.push_back(line);
                line.clear();
            }
            else
                line += buf[i];
        }
    }
    if(!line.empty())
        history.memory.push_back(line);
    close(fd);
    history.l = 0;
    history.r = history.memory.size()-1;
}

void saveHistory(){
    char* homedir = getenv("HOME");
    char path[512];
    snprintf(path, sizeof(path), "%s/history.txt", homedir);
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if(fd < 0) return;

    for(const auto &cmd : history.memory){
        write(fd, cmd.c_str(), cmd.size());
        write(fd, "\n", 1);
    }
    close(fd);
}

void addHistory(char* command){
    if(history.memory.size() == 20){
        history.memory.erase(history.memory.begin());
    }
    history.memory.push_back(command);
    history.r = history.memory.size()-1;
    history.l = (history.memory.empty()) ? -1 : 0;
}

void handleHistory(char* args[]){
    int n = 10;
    if(args[1] != nullptr){
        n = atoi(args[1]);
        if(n <= 0 || n > 10) n = 10;
    }

    int size = history.memory.size();
    int start = (size >= n) ? size-n : 0;
    for(int i = start; i< size; i++){
            cout << history.memory[i] << endl;
    }
}