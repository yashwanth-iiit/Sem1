#ifndef GENERIC_H
#define GENERIC_H

#include <string>
#include <climits>
#include <vector>
#include <deque>
#include <unistd.h>

using namespace std;

extern char cwd[PATH_MAX];
extern char hostname[HOST_NAME_MAX];
extern char *home;
extern char *username;
extern string oldpwd;
extern bool background;
extern bool redirect;
extern bool isPipe;
extern pid_t foreground_pid;

struct Command
{
    vector<char*> args;
    char* input_file = nullptr;
    char* output_file = nullptr;
    bool append = false;
};

extern vector<Command> commands;
extern Command cur_command;


struct cmdHistory{
    int l = -1, r = -1;
    vector<string> memory;
};

extern cmdHistory history; 

void initializeGlobals();
void printPrompt();
void parseCommands(char**);
void upArrow();
void downArrow(); 

#endif