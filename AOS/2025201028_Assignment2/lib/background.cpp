#include <iostream>
#include <unistd.h>
#include <cstring>
#include "generic.h"
#include <sys/types.h>
#include <sys/wait.h>

using namespace std;

void handleBg(char* args[]){
    if(args[0] == nullptr) return;

    pid_t pid = fork();

    if(pid < 0){
        perror("Failed to create background process");
        return;
    }
    
    if(pid == 0){
        execvp(args[0], args);
        perror("Failed to run process");
        exit(1);
    }
    else{
        if(!background) foreground_pid = pid;
        else foreground_pid = 0;
        int status;

        if(background)
            cout<<"Running Process : " << pid << endl;
        else{
            waitpid(pid, &status, WUNTRACED);
            // if(WIFSTOPPED(status)){
            //     //cout << pid << " Stopped" << endl;
            // }
            // else if(WIFEXITED(status)){
            //     //cout << pid << " Exited" << endl;
            // }
            // else if(WIFSIGNALED(status)){
            //     //cout << pid << " Killed" << endl;
            // }
        }
    }
}