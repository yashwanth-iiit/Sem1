#include <stddef.h>
#include <stdlib.h>
#include <iostream>
#include <string>
#include <unistd.h>
#include "generic.h"
#include <cstring>

using namespace std;

void handleCD(char* args[]){
    size_t size = 0;
    while(args[size] != nullptr) size++;

    getcwd(cwd, sizeof(cwd));
    oldpwd = cwd;
    
    if(size < 2){
        if(chdir(home) != 0){
            perror("Unable to change to home directory");
            return;
        }
         //printPrompt();
         return;
    }
    if(chdir(args[1]) != 0){
        perror("cd .. not possible");
        return;
    }
    // else
    //     printPrompt();
    return;
}