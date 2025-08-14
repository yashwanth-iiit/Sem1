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

#define MAX_BUFFER_SIZE 1048576


int main(int argno, char* args[]){

	// Check if the number of arguments is less than 3
	if(argno < 3 || argno > 5){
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
		usleep(25000);
    }

    cout << endl;
	
	// Create a directory for the assignment
	char* dir = "Assignment1";
	cout << "\n\n-----> Creating directory : " << dir << endl;
	mkdir(dir, 0700);
	chdir(dir);
	cout << "-----> Successfully created : " << dir << endl;


	//Create an output filename based on the flag and input filename
	char output_filename[100];
	sprintf(output_filename, "%d_%s", flag, input_filename);
	cout << "\n\n-----> Creating output file: " << output_filename << endl;
	int out_fd = open(output_filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if(out_fd < 0){
		perror("Error creating output file");
		return 1;
	}
	cout << "-----> Successfully created : " << output_filename << endl;

	cout << "\n\n-----> Reversal Operation mode : " << flag << endl;
	// Check the flag and perform the corresponding operation
    if(flag == 0){ /*Block-wise reversal*/
        if(argno != 4) {
			perror("Incorrect usage ./a.out <input_filename> 0 block-size\n");
			return 1;
		}else { 
			ssize_t  block_size_int = atoi(args[3]);
			char* buffer = (char*)malloc(block_size_int);
			if(!buffer) {
				perror("Memory allocation failed");
				return 1;
			}
			ssize_t bytesread;
			
			cout << "\n\n\t-----> BLOCK-TYPE REVERSAL" << endl;
			cout << "\n\t-----> Block-size : " << block_size_int << endl;
			cout << "\n\t-----> Input file : " << input_filename << endl;

			
			ssize_t progressbar_size = 0, current_progress = 0;

			progressbar_size = lseek(in_fd, 0, SEEK_END);
			lseek(in_fd, 0, SEEK_SET);

			cout << "\n\t\tPROGRESS - 0% - []";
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
				if(status > 100)status = 100;
				cout<<"\r\t\tPROGRESS - " + to_string(status) + "% - [" + showbar + "]"<<flush;
			}
			free(buffer);
			cout<<"\n\n\t-----> File reversal completed" << endl;
			cout << "\t-----> Output file : " << "Asignment1/" << output_filename << endl;
		}   
    }
	else if(flag == 1){ /*Fullfile reversal*/
		if(argno != 3){
            perror("Incorrect usage ./a.out <input_filename> 1\n");
			return 1;
		}else {
			// Get the size of the input file
			off_t filesize = lseek(in_fd, 0, SEEK_END);
			lseek(in_fd,0,SEEK_SET);

			ssize_t buffer_size = MAX_BUFFER_SIZE;
			char* buffer = (char*)malloc(buffer_size);
			if(!buffer) {
				perror("Memory allocation failed");
				return 1;
			}

			cout << "\n\n\t-----> FULL FILE REVERSAL" << endl;
			cout << "\n\t-----> Input file : " << input_filename << endl;

			
			ssize_t progressbar_size = 0, current_progress = 0;

			progressbar_size = lseek(in_fd, 0, SEEK_END);
			lseek(in_fd, 0, SEEK_SET);
			
			cout << "\n\t\tPROGRESS - 0% - []";

			off_t pos = filesize;
			while(pos > 0){
				size_t to_read = (pos > (off_t)buffer_size) ? buffer_size : pos;
				pos -= to_read;

				lseek(in_fd, pos, SEEK_SET);
			
				ssize_t bytesread = read(in_fd, buffer, to_read);
			
				for(int i = 0; i < bytesread / 2; i++){
					char temp = buffer[i];
					buffer[i] = buffer[bytesread-i-1];
					buffer[bytesread-i-1] = temp;
				}
				// Write the reversed content to the output file
				if(write(out_fd, buffer, bytesread) < 0){
					perror("write");
					free(buffer);
					return 1;
				}

				current_progress += bytesread;
				float status = (float)current_progress/progressbar_size * 100;
				string showbar = "";
				for(int i=0; i<(int)status/5; i++) showbar += "#"; 
				if(status > 100)status = 100;
				cout<<"\r\t\tPROGRESS - " + to_string(status) + "% - [" + showbar + "]"<<flush;
			}
			free(buffer);
			cout<<"\n\n\t-----> File reversal completed" << endl;
			cout << "\t-----> Output file : " << "Asignment1/" << output_filename << endl;
		}
	}
	else if(flag == 2){ /*Start and End reversal*/
		if(argno != 5){
            perror("Incorrect usage ./a.out <input_file> 2 <start_index> <end_index>\n");
			return 1;
		}else {
			
			int start_index = atoi(args[3]);
			int end_index  	= atoi(args[4]);

			size_t buffer_size = MAX_BUFFER_SIZE;
			char* buffer = (char*)malloc(buffer_size);
			if(!buffer) {
				perror("Memory allocation failed");
				return 1;
			}

			cout << "\n\t-----> PARTIAL RANGE REVERSAL" << endl;
			cout << "\t-----> Input file : " << input_filename << endl;

			
			ssize_t progressbar_size = 0, current_progress = 0;

			progressbar_size = lseek(in_fd, 0, SEEK_END);
			lseek(in_fd, 0, SEEK_SET);
			
			cout << "\n\t\tPROGRESS - 0% - []";

			/*1st Block reversal - read backwards from start_index*/
			off_t pos = start_index;
			while(pos > 0) {
				size_t to_read = (pos > (off_t)buffer_size) ? buffer_size : pos;
				pos -= to_read;
				
				lseek(in_fd, pos, SEEK_SET);
				ssize_t bytesread = read(in_fd, buffer, to_read);
				
				// Reverse the buffer content
				for(int i = 0; i < bytesread / 2; i++){
					char temp = buffer[i];
					buffer[i] = buffer[bytesread-i-1];
					buffer[bytesread-i-1] = temp;
				}
				
				if(write(out_fd, buffer, bytesread) < 0){
					perror("write");
					free(buffer);
					return 1;
				}
				current_progress += bytesread;
				float status = (float)current_progress/progressbar_size * 100;
				string showbar = "";
				for(int i=0; i<(int)status/5; i++) showbar += "#"; 
				if(status > 100)status = 100;
				cout<<"\r\t\tPROGRESS - " + to_string(status) + "% - [" + showbar + "]"<<flush;
			}

			/*Writing 2nd block as it is*/
			lseek(in_fd, start_index, SEEK_SET);
			off_t remaining = end_index - start_index + 1;
			while(remaining > 0) {
				size_t to_read = (remaining > (off_t)buffer_size) ? buffer_size : remaining;
				ssize_t bytesread = read(in_fd, buffer, to_read);
				if(bytesread <= 0) break;
				
				if(write(out_fd, buffer, bytesread) < 0){
					perror("write");
					free(buffer);
					return 1;
				}
				remaining -= bytesread;
				current_progress += bytesread;
				float status = (float)current_progress/progressbar_size * 100;
				string showbar = "";
				for(int i=0; i<(int)status/5; i++) showbar += "#"; 
				if(status > 100)status = 100;
				cout<<"\r\t\tPROGRESS - " + to_string(status) + "% - [" + showbar + "]"<<flush;
			}

			/*Writing 3rd Block reversal*/
			off_t filesize = lseek(in_fd, 0, SEEK_END);
			off_t block3_start = end_index + 1;
			off_t block3_size = filesize - block3_start;
			
			if(block3_size > 0) {
				// Read backwards from end of file
				pos = filesize;
				while(pos > block3_start) {
					size_t to_read = (pos - block3_start > (off_t)buffer_size) ? buffer_size : (pos - block3_start);
					pos -= to_read;
					
					lseek(in_fd, pos, SEEK_SET);
					ssize_t bytesread = read(in_fd, buffer, to_read);
					
					// Reverse the buffer content
					for(int i = 0; i < bytesread / 2; i++){
						char temp = buffer[i];
						buffer[i] = buffer[bytesread-i-1];
						buffer[bytesread-i-1] = temp;
					}
					
					if(write(out_fd, buffer, bytesread) < 0){
						perror("write");
						free(buffer);
						return 1;
					}
				current_progress += bytesread;
				float status = (float)current_progress/progressbar_size * 100;
				string showbar = "";
				for(int i=0; i<(int)status/5; i++) showbar += "#"; 
				if(status > 100)status = 100;
				cout<<"\r\t\tPROGRESS - " + to_string(status) + "% - [" + showbar + "]"<<flush;
				}
			}
			free(buffer);
			cout<<"\n\n\t-----> File reversal completed" << endl;
			cout << "\t-----> Output file : " << "Asignment1/" << output_filename << endl;
		}
	}
	else{
		perror("Invalid flag");
		return 1;
	}
	close(in_fd);
	close(out_fd);
	cout<<"\n\n----->Exiting"<<endl;
    return 0;
}
