#include <iostream>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <csignal>
#include <cstdlib>
#include <termios.h>

#include "generic.h"
#include "cd.h"
#include "echo.h"
#include "custom_pwd.h"
#include "history.h"
#include "ls.h"
#include "background.h"
#include "search.h"
#include "ioredirection.h"
#include "custom_signal.h"
#include "pinfo.h"


using namespace std;


int main(){

    loadHistory();

    signal(SIGINT, ctrl_c);
    signal(SIGTSTP, ctrl_z);
    initializeGlobals();
    
    while(1){
        printPrompt();

        char command[256];
        cin.getline(command, 256);

        //handling ctrl-D
        if(cin.eof()){
            cout << "Log out session";
            break;
        }

        addHistory(command);

        char* args[256];

        args[0] = strtok(command, " ;\t");
        
        int i=1;
        while((args[i++] = strtok(nullptr, " ;\t")) != nullptr);

        i=0;
        while(args[i] != nullptr) i++;

        background = false;
        if(i > 0 && strcmp(args[i-1], "&") == 0){
            background = true;
            args[i-1] = nullptr;
        }

        redirect = false;
        i = 0;
        while(args[i] != nullptr){
            if((i > 0 && strcmp(args[i], "<") == 0) || 
                (i > 0 && strcmp(args[i], ">") == 0) || 
                (i > 0 && strcmp(args[i], ">>") == 0)){           
                redirect = true;
                break;
            }
            i++;
        }
        
        isPipe = false;
        i = 0;
        while(args[i] != nullptr){
            if(i > 0 && strcmp(args[i], "|") == 0){           
                isPipe = true;
                break;
            }
            i++;
        }

        if(args[0] == nullptr)
            continue;

        if(redirect || isPipe)                      handleIOredirect(args);
        else if(strcmp(args[0], "exit") == 0)       break;
        else if(strcmp(args[0], "cd") == 0)         handleCD(args);
        else if(strcmp(args[0], "echo") == 0)       handleEcho(args);
        else if(strcmp(args[0], "pwd") == 0)        handlePwd();
        else if(strcmp(args[0], "history") == 0)    handleHistory(args);
        else if(strcmp(args[0], "ls") == 0)         handleLs(args);
        else if(strcmp(args[0], "search") == 0)     handleSearch(args);
        else if(strcmp(args[0], "pinfo") == 0)      handlePinfo(args);
        else                                        handleBg(args);

        cout << endl;
    }
    saveHistory();

    return 0;
}