#include <stdio.h>
#include <unistd.h>
#include <pwd.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "pwd.h"

void pwd(char* curr_dir){
    getcwd(curr_dir, PATH_MAX);
    printf("%s\n",curr_dir);
}