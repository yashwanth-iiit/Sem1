#include <iostream>
#include <unistd.h>
#include <fstream>
#include "generic.h"

using namespace std;

void handlePinfo(char* args[]){
    pid_t pid;
    if(args[1] != nullptr)
        pid = stoi(args[1]);
    else
        pid = getpid();

    ifstream statFile("/proc/" + to_string(pid) + "/stat");

    string notNeeded, status, vm;
    statFile >> notNeeded >> notNeeded >> status;

    for(int i=0;i<19;i++)statFile>>notNeeded;
    statFile >> vm;

    char buf[256];
    string path = "/proc/" + to_string(pid) + "/exe";
    int returnValue = readlink(path.c_str(), buf, sizeof(buf));
    if(returnValue == -1){
        perror("Unable to open symlink file");
        return;
    }
    else{
        buf[returnValue] = '\0';
        cout << "Process Status -- " << status;
        if(!background)
            cout << "+" <<endl;
        cout << "memory -- " << vm << endl;
        cout << "Executable Path -- " << buf << endl;
    }

    return;
}