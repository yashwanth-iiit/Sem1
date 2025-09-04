#include "generic.h"
#include <unistd.h>
#include <stdlib.h>
#include <iostream>
#include <cstring>
#include <vector>

using namespace std;

char cwd[PATH_MAX];
char hostname[HOST_NAME_MAX];
char *home;
char *username;
std::string oldpwd = "";
cmdHistory history;
bool background;
bool redirect;
bool isPipe;
vector<Command> commands;
Command cur_command;
pid_t foreground_pid = 0;

void initializeGlobals(){
    username = getenv("USER");
    if(username == NULL){
        perror("Unable to get username");
        exit(EXIT_FAILURE);
    }

    if(gethostname(hostname, sizeof(hostname)) != 0){
        perror("Unable to get hostname");
        exit(EXIT_FAILURE);
    }

    home = getenv("HOME");
    if(home == NULL){
        perror("Unable to get home directory");
        exit(EXIT_FAILURE);
    }

    if(getcwd(cwd, sizeof(cwd)) == NULL){
        perror("Unable to get current working directory");
        exit(EXIT_FAILURE);
    }
}

void printPrompt(){
    getcwd(cwd, sizeof(cwd));
    string curPath = cwd;
    string checkPath = home;

    string relativePath;
    if(curPath.find(checkPath) == 0){
        relativePath = curPath.substr(checkPath.size());
        if(relativePath.empty()) relativePath = "~";
        else relativePath = "~" + relativePath;
    }
    else{
        relativePath = curPath;
    }

    string prompt = (string)username + "@" + (string)hostname + ":" + (string)relativePath + "> ";
    cout << prompt;
}

void parseCommands(char* args[]){
    for(int i=0; args[i] != nullptr; i++){
        if(strcmp(args[i], "|") == 0){
            isPipe = true;
            if(!cur_command.args.empty()){
                cur_command.args.push_back(nullptr);
                commands.push_back(cur_command);
            }
            cur_command = Command{};
        }
        else if(strcmp(args[i], "<") == 0){
            redirect = true;
            cur_command.input_file = args[++i];
        }
        else if(strcmp(args[i], ">") == 0){
            redirect = true;
            cur_command.output_file = args[++i];
        }
        else if(strcmp(args[i], ">>") == 0){
            redirect = true;
            cur_command.output_file = args[++i];
            cur_command.append = true;
        }
        else{
            cur_command.args.push_back(args[i]);
        }
    }
    if(!cur_command.args.empty()){
        cur_command.args.push_back(nullptr);
        commands.push_back(cur_command);
    }
}
