#include <iostream>
#include <csignal>
#include "generic.h"

using namespace std;

void ctrl_c(int sig){
    if(background) return;
    if(foreground_pid != 0){
        kill(foreground_pid, SIGINT);
        cout << "\nProcess killed : " << foreground_pid << endl;
        foreground_pid = 0;
    }
}

void ctrl_z(int sig){
    if(background) return;
    if(foreground_pid != 0){
        kill(foreground_pid, SIGTSTP);
        cout << "\nProcess stopped : " << foreground_pid << endl;
    }
    else{
        cout << endl;
        signal(SIGTSTP, SIG_DFL);  
        raise(SIGTSTP);
        signal(SIGTSTP, ctrl_z); 
    }
}