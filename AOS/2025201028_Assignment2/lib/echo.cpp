#include <iostream>
#include <string>

using namespace std;

void handleEcho(char* args[]){
    size_t size = 1;
    string res = "";
    while(args[size] != nullptr){
        res += string(args[size]);
        res += " ";
        size++;
    }
    
    cout<<res;

    return;
}

