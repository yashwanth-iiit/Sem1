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
    printf("%d. User has read permissions on %s:\t%s\n", d++, name, (mode & S_IRUSR) ? "Yes" : "No");
    printf("%d. User has write permission on %s:\t%s\n", d++, name, (mode & S_IWUSR) ? "Yes" : "No");
    printf("%d. User has execute permission on %s:\t%s\n", d++, name, (mode & S_IXUSR) ? "Yes" : "No");

    printf("%d. Group has read permissions on %s:\t%s\n", d++, name, (mode & S_IRGRP) ? "Yes" : "No");
    printf("%d. Group has write permission on %s:\t%s\n", d++, name, (mode & S_IWGRP) ? "Yes" : "No");
    printf("%d. Group has execute permission on %s:\t%s\n", d++, name, (mode & S_IXGRP) ? "Yes" : "No");

    printf("%d. Others has read permissions on %s:\t%s\n", d++, name, (mode & S_IROTH) ? "Yes" : "No");
    printf("%d. Others has write permission on %s:\t%s\n", d++, name, (mode & S_IWOTH) ? "Yes" : "No");
    printf("%d. Others has execute permission on %s:\t%s\n", d++, name, (mode & S_IXOTH) ? "Yes" : "No");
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
	int flag = atoi(args[4]);

    //To get Stats of files
    struct stat st;

    printf("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n");
    if(stat(dir, &st) == 0 && S_ISDIR(st.st_mode))
        printf("%d. Directory is created: Yes\n", d++);
    else
        printf("%d. Directory is created: No\n", d++);
    
	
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
                printf("%d. Whether file contents are correctly processed: Yes\n",d++);
            else
                printf("%d. Whether file contents are correctly processed: No\n",d++);

            if(stat(newfilepath, &fs1) == 0 && stat(oldfilepath, &fs2) == 0 && fs1.st_size == fs2.st_size)
                printf("%d. Both Files Sizes are Same: Yes\n", d++);
            else
                printf("%d. Both Files Sizes are Same: No\n", d++);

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
    else if(flag == 1){
        if(argno != 5){
            perror("Incorrect usage : ./a.out <newfilepath> <oldfilepath> <directory> <flag>\n");
			return 1;
		}else {
			// Get the size of the input file
			off_t size = lseek(oldf_fd, 0, SEEK_END);
			char buffer_new[size], buffer_old[size];
			lseek(oldf_fd,0,SEEK_SET);
			
			ssize_t bytesread_new, bytesread_old;
            ssize_t oldtotal, newtotal;
            struct stat fs1, fs2;

            bool check = true;
			
			while((bytesread_new = read(newf_fd, buffer_new, size)) > 0 &&
                    (bytesread_old = read(oldf_fd, buffer_old, size)) > 0 && check){
                if(bytesread_new != bytesread_old) check = false;
                newtotal += bytesread_new;
                oldtotal += bytesread_old;
				for(int i = 0; i < bytesread_new; i++){
					if(buffer_new[i] != buffer_old[bytesread_old-1-i]) 
                        check = false;
				}
			}
            
            if(check == true)
                printf("%d. Whether file contents are correctly processed: Yes\n",  d++);
            else
                printf("%d. Whether file contents are correctly processed: No\n", d++);

            if(stat(newfilepath, &fs1) == 0 && stat(oldfilepath, &fs2) == 0 && fs1.st_size == fs2.st_size)
                printf("%d. Both Files Sizes are Same: Yes\n", d++);
            else
                printf("%d. Both Files Sizes are Same: No\n", d++);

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
    else if(flag == 2){
        if(argno != 7){
            perror("Incorrect usage ./a.out <newfilepath> <oldfilepath> <directory> <flag> <start_index> <end_index>\n");
			return 1;
		}else {
			
			int start_index = atoi(args[5]);
			int end_index  	= atoi(args[6]);

			/*1st Block reversal*/
			off_t size1 = start_index;
			char buffer_new[size1], buffer_old[size1];
			ssize_t bytesread_new, bytesread_old;
            ssize_t oldtotal = 0, newtotal = 0;
            struct stat fs1, fs2;
            bool check = true;

			bytesread_new = read(newf_fd, buffer_new, size1);
            bytesread_old = read(oldf_fd, buffer_old, size1);

            newtotal += bytesread_new;
            oldtotal += bytesread_old;

            if(bytesread_new != bytesread_old) check = false;
			
			for(int i = 0; i < bytesread_new; i++){
					if(buffer_new[i] != buffer_old[bytesread_old-1-i])
                        check = false;
			}
            


			/*Writing 2nd block as it is*/
			lseek(newf_fd, start_index, SEEK_SET);
            lseek(oldf_fd, start_index, SEEK_SET);
			off_t size2 = end_index - start_index + 1;
			char buffer2_new[size2], buffer2_old[size2];

			bytesread_new = read(newf_fd, buffer2_new, size2);
            bytesread_old = read(oldf_fd, buffer2_old, size2);
            newtotal += bytesread_new;
            oldtotal += bytesread_old;

            if(bytesread_new != bytesread_old) check = false;
			
			for(int i = 0; i < bytesread_new; i++){
					if(buffer2_new[i] != buffer2_old[i])
                        check = false;
			}


			/*Writing 3rd Block reversal*/
			off_t filesize = lseek(newf_fd, 0, SEEK_END);
			off_t size3 = filesize - (end_index+1);		
			lseek(newf_fd, end_index+1, SEEK_SET);
            lseek(oldf_fd, end_index+1, SEEK_SET);
			char buffer3_new[size3], buffer3_old[size3];
			
			bytesread_new = read(newf_fd, buffer3_new, size3);
            bytesread_old = read(oldf_fd, buffer3_old, size3);
            newtotal += bytesread_new;
            oldtotal += bytesread_old;
            
            if(bytesread_new != bytesread_old) check = false;

			
			for(int i = 0; i < bytesread_new; i++){
					if(buffer3_new[i] != buffer3_old[bytesread_old -1 -i])
                        check = false;
			}


            if(check == true)
                printf("%d. Whether file contents are correctly processed: Yes\n",  d++);
            else
                printf("%d. Whether file contents are correctly processed: No\n", d++);

            if(stat(newfilepath, &fs1) == 0 && stat(oldfilepath, &fs2) == 0 && fs1.st_size == fs2.st_size)
                printf("%d. Both Files Sizes are Same: Yes\n", d++);
            else
                printf("%d. Both Files Sizes are Same: No\n", d++);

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
