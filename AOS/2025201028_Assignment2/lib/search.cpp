#include <iostream>
#include "generic.h"
#include <unistd.h>
#include <dirent.h>
#include <cstring>

using namespace std;

string find(const char* path,const char* name){
    DIR* dir;
    dir = opendir(path);
    if(dir == nullptr)
        return "False";
    
    struct dirent *files;
    while((files = readdir(dir)) != nullptr){
        char *check = files->d_name;

        if(strcmp(check, ".") == 0 || strcmp(check,"..")==0)
            continue;
        
        if(strcmp(check, name) == 0){
            closedir(dir);
            return "True";
        }
        if(files->d_type == DT_DIR){
            string dirpath = string(path) + "/" + check;
            if(find(dirpath.c_str(), name) == "True"){
                closedir(dir);
                return "True";
            }
        }
    }
    closedir(dir);
    return "False";
}

void handleSearch(char* args[]){
    getcwd(cwd,sizeof(cwd));
    if(args[1] == nullptr){
        perror("Specify file or directory");
        return;
    }
    else{
        cout << find(cwd, args[1]);   
    }
}