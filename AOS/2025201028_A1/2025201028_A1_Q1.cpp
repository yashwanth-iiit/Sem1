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



int main(int argno, char* args[]){

    int flag = atoi(args[2]);
    char* input_filename = args[1];
	int in_fd = open(args[1], O_RDONLY);
	

	const char* dir = "Assignment1";
	cout << "Creating directory: " << dir << endl;
	mkdir(dir, 0700);
	chdir(dir);

    if(flag == 0){ /*Block-wise reversal*/
        if(argno != 4)
            perror("Incorrect usage ./a.out <input_filename> 0 block-size\n");
        else {
			char*  block_size_str = args[3];
			string temp = "0_" + string(input_filename);
			char * output_filename = new char[temp.size()+1];
			strcpy(output_filename,temp.c_str());
			int out_fd = open(output_filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
			ssize_t  block_size_int = atoi(block_size_str);
			
			char* buffer = (char*) malloc(block_size_int);
			
			ssize_t bytesread;
			
			while((bytesread = read(in_fd, buffer, block_size_int)) > 0){
				for(int i = 0; i < bytesread / 2; i++){
					char temp = buffer[i];
					buffer[i] = buffer[bytesread-i-1];
					buffer[bytesread-i-1] = temp;
				}
				
				if(write(out_fd, buffer, bytesread) < 0){
					perror("write");
				}
			}
		}
    }
	else if(flag == 1){ /*Fullfile reversal*/
		if(argno != 3)
            perror("Incorrect usage ./a.out <input_filename> 1\n");
        else {
			string temp = "1_" + string(input_filename);
			char * output_filename = new char[temp.size()+1];
			strcpy(output_filename,temp.c_str());
			int out_fd = open(output_filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
			off_t size = lseek(in_fd, 0, SEEK_END);

			
			char* buffer = (char*) malloc(size);

			lseek(in_fd,0,SEEK_SET);
			
			ssize_t bytesread;
			
			while((bytesread = read(in_fd, buffer, size)) > 0){
				for(int i = 0; i < bytesread / 2; i++){
					char temp = buffer[i];
					buffer[i] = buffer[bytesread-i-1];
					buffer[bytesread-i-1] = temp;
				}
				
				if(write(out_fd, buffer, bytesread) < 0){
					perror("write");
				}
			}
		}
	}
	else if(flag == 2){ /*Start and End reversal*/
		if(argno != 5)
            perror("Incorrect usage ./a.out <input_file> 2 <start_index> <end_index>\n");
        else {
			string tempfile = "2_" + string(input_filename);
			char * output_filename = new char[tempfile.size()+1];
			strcpy(output_filename,tempfile.c_str());
			int out_fd = open(output_filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
			
			int start_index = atoi(args[3]);
			int end_index  	= atoi(args[4]);

			/*1st Block reversal*/
			off_t size1 = start_index;
			char* buffer = (char*) malloc(size1);
			ssize_t bytesread; 

			bytesread = read(in_fd, buffer, size1);
			
			for(int i = 0; i < bytesread / 2; i++){
					char temp = buffer[i];
					buffer[i] = buffer[bytesread-i-1];
					buffer[bytesread-i-1] = temp;
			}
			write(out_fd, buffer, bytesread);


			/*Writing 2nd block as it is*/
			lseek(in_fd, start_index, SEEK_SET);
			off_t size2 = end_index - start_index + 1;
			char* temp = (char*) realloc(buffer, size2);
			buffer = temp;

			bytesread = read(in_fd, buffer, size2);
			write(out_fd, buffer, bytesread);

			/*Writing 3rd Block reversal*/
			off_t filesize = lseek(in_fd, 0, SEEK_END);
			off_t size3 = filesize - (end_index+1);		
			lseek(in_fd, end_index+1, SEEK_SET);
			temp = (char*) realloc(buffer, size3);
			buffer = temp;
			
			bytesread = read(in_fd, buffer, size3);
			for(int i = 0; i < bytesread / 2; i++){
				char temp = buffer[i];
				buffer[i] = buffer[bytesread-i-1];
				buffer[bytesread-i-1] = temp;
			}
				
			write(out_fd, buffer, bytesread);
			}
		}

    return 0;
}
