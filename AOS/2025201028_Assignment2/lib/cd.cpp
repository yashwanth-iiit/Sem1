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

    if(getcwd(cwd, sizeof(cwd))==nullptr){
        perror("getcwd failed in cd");
        return;
    }
    
    const char* target = nullptr;
    if(size < 2) {  // no argument, go to home
        target = home;
    } else if(strcmp(args[1], "-") == 0) {  // cd -
        target = oldpwd.c_str();  // use previous dir
    } else if(strcmp(args[1], "~") == 0) { // cd ~
        target = home;
    } else {
        target = args[1];  // user-specified path
    }

    if(chdir(target) != 0) {
        perror("cd not possible");
        return;
    }

    oldpwd = string(cwd);
}