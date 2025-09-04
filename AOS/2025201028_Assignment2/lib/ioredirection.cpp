#include <iostream>
#include <cstring>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include "generic.h"

using namespace std;

void handleIOredirect(char** args){
    commands.clear();
    cur_command = Command{};
    isPipe = false;
    redirect = false;

    parseCommands(args);

    int n = commands.size();
    cout << "n : " << n << endl;
    for(int i=0;i<n;i++){
        for(int j=0; commands[i].args[j] != nullptr; j++)
            cout << commands[i].args[j]<<" ";
        cout << endl;
    }

    int pipes[max(1,n-1)][2];

    if(n>1)
        for(int i=0; i<n-1;i++){
            if(pipe(pipes[i]) == -1){
                perror("Failed to create Pipe");
                return;
            }
        }

    for(int i = 0; i<n; i++){
        pid_t pid = fork();

        if(pid == 0){
            if(i==0 && commands[i].input_file){
                int in_fd = open(commands[i].input_file, O_RDONLY);
                if(in_fd < 0){
                    perror("Unable to perform redirect/pipe function : 1");
                    exit(1);
                }
                dup2(in_fd, STDIN_FILENO);
                close(in_fd);
            }
            else if(i > 0){
                dup2(pipes[i-1][0], STDIN_FILENO);
            }

            if(i == n-1 && commands[i].output_file){
                int flags = O_WRONLY | O_CREAT | (commands[i].append ? O_APPEND : O_TRUNC);
                int out_fd = open(commands[i].output_file, flags, 0644);
                if(out_fd < 0){
                    perror("Unable to perform redirect/pipe function : 2");
                    exit(1);
                }
                dup2(out_fd, STDOUT_FILENO);
                close(out_fd);
            }
            else if(i < n-1){
                dup2(pipes[i][1], STDOUT_FILENO);
            }

            for(int j=0; j<n-1; j++){
                close(pipes[j][0]);
                close(pipes[j][1]);
            }

            execvp(commands[i].args[0], commands[i].args.data());
            perror("Failed io redirect/pipe : 3");
            exit(1);
        }
    }

    if(n > 1)
        for(int i=0; i<n-1; i++){
            close(pipes[i][0]);
            close(pipes[i][1]);
        }

    for(int i=0; i<n; i++){
        wait(nullptr);
    }

}