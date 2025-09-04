#include <iostream>
#include <unistd.h>
#include "generic.h"

using namespace std;

void handlePwd(){
    getcwd(cwd, sizeof(cwd));
    cout<<cwd;
}