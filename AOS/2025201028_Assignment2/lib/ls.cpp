#include <iostream>
#include <cstring>
#include <vector>
#include <dirent.h>
#include <sys/stat.h>
#include <iomanip>
#include <pwd.h>
#include <ctime>
#include <grp.h>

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


    if(lonfFormat == false){
        struct dirent **files;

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
        struct dirent **files;
    
        int n = scandir(".", &files, 0, alphasort);
        if (n < 0) {
            perror("Cannot scan directory");
            return;
        }
        
        for(int i = 0; i < n; i++) {
            if(files[i]->d_name[0] == '.' && !showAll) {
                free(files[i]);
                continue;
            }
        
        if(stat(files[i]->d_name, &fs) == 0) {
            cout << ((S_ISDIR(fs.st_mode)) ? "d" : "-");
            cout << ((fs.st_mode & S_IRUSR) ? "r" : "-");
            cout << ((fs.st_mode & S_IWUSR) ? "w" : "-");
            cout << ((fs.st_mode & S_IXUSR) ? "x" : "-");
            cout << ((fs.st_mode & S_IRGRP) ? "r" : "-");
            cout << ((fs.st_mode & S_IWGRP) ? "w" : "-");
            cout << ((fs.st_mode & S_IXGRP) ? "x" : "-");
            cout << ((fs.st_mode & S_IROTH) ? "r" : "-");
            cout << ((fs.st_mode & S_IWOTH) ? "w" : "-");
            cout << ((fs.st_mode & S_IXOTH) ? "x" : "-");
            
            cout << " " << setw(3) << fs.st_nlink;
            struct passwd *pw = getpwuid(fs.st_uid);
            struct group  *gr = getgrgid(fs.st_gid);
            cout << " " << setw(8) << (pw ? pw->pw_name : to_string(fs.st_uid));
            cout << " " << setw(8) << (gr ? gr->gr_name : to_string(fs.st_gid));
            cout << " " << setw(8) << fs.st_size;
            
            char timebuf[64];
            strftime(timebuf, sizeof(timebuf), "%b %d %H:%M", localtime(&fs.st_mtime));
            cout << " " << timebuf;
            
            cout << " " << files[i]->d_name << endl;
        }
        free(files[i]);
    }
    free(files);
    }
}