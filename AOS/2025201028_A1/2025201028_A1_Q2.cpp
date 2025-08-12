#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string>
#include <algorithm>
#include <cstring>
#include <iostream>

using namespace std;

int d = 1;

void print_perms(mode_t mode, char* name){
    printf("User has read permissions on %s: %s\n", name, (mode & S_IRUSR) ? "Yes" : "No");
    printf("User has write permission on %s: %s\n", name, (mode & S_IWUSR) ? "Yes" : "No");
    printf("User has execute permission on %s: %s\n", name, (mode & S_IXUSR) ? "Yes" : "No");

    printf("Group has read permissions on %s: %s\n", name, (mode & S_IRGRP) ? "Yes" : "No");
    printf("Group has write permission on %s: %s\n", name, (mode & S_IWGRP) ? "Yes" : "No");
    printf("Group has execute permission on %s: %s\n", name, (mode & S_IXGRP) ? "Yes" : "No");

    printf("Others has read permissions on %s: %s\n", name, (mode & S_IROTH) ? "Yes" : "No");
    printf("Others has write permission on %s: %s\n", name, (mode & S_IWOTH) ? "Yes" : "No");
    printf("Others has execute permission on %s: %s\n", name, (mode & S_IXOTH) ? "Yes" : "No");
}


int main(int argno, char* args[]){

    //check the number of args
	if(argno < 5){
		perror("Incorrect usage ./a.out <newfilepath> <oldfilepath> <directory> <flag> <args>\n");
		return 1;
	}

	//Get File descriptor of newfile
    char* newfilepath = args[1];
	int newf_fd = open(args[1], O_RDONLY);
	if(newf_fd < 0){
		perror("Error opening input file");
		return 1;
	}

    //Get File descriptor of oldfile    
    char* oldfilepath = args[2];
	int oldf_fd = open(args[2], O_RDONLY);
	if(oldf_fd < 0){
		perror("Error opening input file");
		return 1;
	}

    //Get Working directory
    char* dir = args[3];

    //Get Flag
	int flag = atoi(args[2]);

    //To get Stats of files
    struct stat st;

    if(stat(dir, &st) == 0 && S_ISDIR(st.st_mode))
        printf("Directory is created: Yes\n");
    else
        printf("Directory is created: No\n");
    
	
    //Verification by Flag
    if(flag == 0){ /*Block-wise reversal*/
        if(argno != 6) {
			perror("Incorrect usage ./a.out <newfilepath> <oldfilepath> <directory>  0 block-size\n");
			return 1;
		}else { 
			ssize_t  block_size_int = atoi(args[5]);
			char buffer_new[block_size_int], buffer_old[block_size_int];
			ssize_t bytesread_new, bytesread_old;
            ssize_t newtotal, oldtotal;
            struct stat fs1, fs2;

            bool check = true;
			
			while((bytesread_new = read(newf_fd, buffer_new, block_size_int)) > 0 && 
                    (bytesread_old = read(oldf_fd, buffer_old, block_size_int)) > 0 && check){
                if(bytesread_new != bytesread_old) check = false;
                newtotal += bytesread_new;
                oldtotal += bytesread_old;
				for(int i = 0; i < bytesread_new; i++){
					if(buffer_new[i] != buffer_old[bytesread_old - 1 - i])
                        check = false;
				}
			}
            if(check == true)
                printf("Whether file contents are correctly processed: Yes\n");
            else
                printf("Whether file contents are correctly processed: No\n");

            if(stat(newfilepath, &fs1) == 0 && stat(oldfilepath, &fs2) == 0 && fs1.st_size == fs2.st_size)
                printf("Both Files Sizes are Same: Yes\n");
            else
                printf("Both Files Sizes are Same: No\n");

            struct stat nfs,ofs,dirs;
            printf("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n");
            if(stat(newfilepath, &nfs) == 0) print_perms(nfs.st_mode, "newfile");
            printf("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n");
            if(stat(oldfilepath, &ofs) == 0) print_perms(ofs.st_mode, "oldfile");
            printf("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n");
            if(stat(dir, &dirs) == 0) print_perms(dirs.st_mode, "directory");
            printf("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n"); 
		}

    }
    return 0;
}
