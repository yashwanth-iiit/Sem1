#include <iostream>
#include <cstring>
#include <vector>
#include <dirent.h>
#include <sys/stat.h>

using namespace std;

bool showAll = false, lonfFormat = false;

void handleLs(char* args[]){
    vector<string> content;
    size_t size = 1;
    while(args[size] != nullptr) size++;

    for(size_t i=1; i < size; i++){
        if(args[i][0] == '-'){
            if(strchr(args[i], 'a'))
                showAll = true;
            if(strchr(args[i], 'l'))
                lonfFormat = true;
        }
        else{
            content.push_back(args[i]);
        }
    }


    DIR *dir;

    if(lonfFormat == false){
        struct dirent **files;

        dir = opendir(".");
        if(dir == nullptr){
            perror("Cannot open directory");
            return;
        }

        int n = scandir(".", &files, 0, alphasort);

        for(int i=0; i<n;i++){
            if(files[i]->d_name[0] == '.' && showAll == false) continue;
            cout<<files[i]->d_name<<" ";
            free(files[i]);
        }
        free(files);
    }
    else{
        struct stat fs;
        

    }
    

}