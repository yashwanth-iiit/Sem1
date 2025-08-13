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

	// Check if the number of arguments is less than 3
	if(argno < 3){
		perror("Incorrect usage ./a.out <input_filename> <flag> <args>\n");
		return 1;
	}

	// Check if the input file exists
    char* input_filename = args[1];
	int in_fd = open(args[1], O_RDONLY);
	if(in_fd < 0){
		perror("Error opening input file");
		return 1;
	}

	// Take the flag from the command line arguments
	int flag = atoi(args[2]);


    string reversed = "MARGORP LASREVER ELIF";
    string original   = "FILE REVERSAL PROGRAM";

    cout<<"\n\n\t\t\t"<<reversed<<flush;

    for (size_t i = 0; i < reversed.size(); i++) {
		reversed[i] = original[i];
		cout<<"\r\r\t\t\t"<<reversed<<flush;
		usleep(75000);
    }

    cout << endl;
	
	// Create a directory for the assignment
	char* dir = "Assignment1";
	mkdir(dir, 0700);
	chdir(dir);
	cout << "\n\n-----> Created directory: " << dir << endl;


	//Create an output filename based on the flag and input filename
	char output_filename[100];
	sprintf(output_filename, "%d_%s", flag, input_filename);
	int out_fd = open(output_filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if(out_fd < 0){
		perror("Error creating output file");
		return 1;
	}

	// Check the flag and perform the corresponding operation
    if(flag == 0){ /*Block-wise reversal*/
        if(argno != 4) {
			perror("Incorrect usage ./a.out <input_filename> 0 block-size\n");
			return 1;
		}else { 
			ssize_t  block_size_int = atoi(args[3]);
			char buffer[block_size_int];
			ssize_t bytesread;
			
			ssize_t progressbar_size = 0, current_progress = 0;

			progressbar_size = lseek(in_fd, 0, SEEK_END);
			lseek(in_fd, 0, SEEK_SET);

			cout << "\n\tPROGRESS - 0% - []";
			while((bytesread = read(in_fd, buffer, block_size_int)) > 0){
				for(int i = 0; i < bytesread / 2; i++){
					char temp = buffer[i];
					buffer[i] = buffer[bytesread-i-1];
					buffer[bytesread-i-1] = temp;
				}
				// Write the reversed block to the output file
				if(write(out_fd, buffer, bytesread) < 0){
					perror("write");
					return 1;
				}
				current_progress += bytesread;
				float status = (float)current_progress/progressbar_size * 100;
				string showbar = "";
				for(int i=0; i<(int)status/5; i++) showbar += "#"; 
				cout<<"\r\tPROGRESS - " + to_string(status) + "% - [" + showbar + "]"<<flush;
				usleep(500);
			}
			cout<<"\n\n-----> File reversal completed\n";
		}   
    }
	else if(flag == 1){ /*Fullfile reversal*/
		if(argno != 3){
            perror("Incorrect usage ./a.out <input_filename> 1\n");
			return 1;
		}else {
			// Get the size of the input file
			off_t size = lseek(in_fd, 0, SEEK_END);
			char buffer[size];
			lseek(in_fd,0,SEEK_SET);
			
			ssize_t bytesread;
			
			while((bytesread = read(in_fd, buffer, size)) > 0){
				for(int i = 0; i < bytesread / 2; i++){
					char temp = buffer[i];
					buffer[i] = buffer[bytesread-i-1];
					buffer[bytesread-i-1] = temp;
				}
				// Write the reversed content to the output file
				if(write(out_fd, buffer, bytesread) < 0){
					perror("write");
					return 1;
				}
			}
		}
	}
	else if(flag == 2){ /*Start and End reversal*/
		if(argno != 5){
            perror("Incorrect usage ./a.out <input_file> 2 <start_index> <end_index>\n");
			return 1;
		}else {
			
			int start_index = atoi(args[3]);
			int end_index  	= atoi(args[4]);

			/*1st Block reversal*/
			off_t size1 = start_index;
			char buffer[size1];
			ssize_t bytesread; 

			bytesread = read(in_fd, buffer, size1);
			
			for(int i = 0; i < bytesread / 2; i++){
					char temp = buffer[i];
					buffer[i] = buffer[bytesread-i-1];
					buffer[bytesread-i-1] = temp;
			}
			if(write(out_fd, buffer, bytesread)<0){
				perror("write");
				return 1;
			}

			/*Writing 2nd block as it is*/
			lseek(in_fd, start_index, SEEK_SET);
			off_t size2 = end_index - start_index + 1;
			char buffer2[size2];

			bytesread = read(in_fd, buffer2, size2);
			if(write(out_fd, buffer2, bytesread)<0){
				perror("write");
				return 1;
			}

			/*Writing 3rd Block reversal*/
			off_t filesize = lseek(in_fd, 0, SEEK_END);
			off_t size3 = filesize - (end_index+1);		
			lseek(in_fd, end_index+1, SEEK_SET);
			char buffer3[size3];
			
			bytesread = read(in_fd, buffer3, size3);
			for(int i = 0; i < bytesread / 2; i++){
				char temp = buffer3[i];
				buffer3[i] = buffer3[bytesread-i-1];
				buffer3[bytesread-i-1] = temp;
			}
				
			if(write(out_fd, buffer3, bytesread)<0){
				perror("write");
				return 1;
			}
		}
	}
	else{
		perror("Invalid flag");
		return 1;
	}
    return 0;
}
