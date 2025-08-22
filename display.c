#include <stdio.h>
#include <unistd.h>
#include <pwd.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "display.h"

char* getUsername(){
    char* username = getenv("USER");
    if (username == NULL) {
        return strdup("unknown");
    }
    return strdup(username);
}

char* getHostname(){
    int namelen = 1024;
    char hostname[namelen];
    gethostname(hostname, namelen);
    char *dot_ptr = strstr(hostname, ".");
    if (dot_ptr) {
        hostname[dot_ptr - hostname] = '\0';
    }
    return strdup(hostname);
}

void display(char* curr_dir, char* home_dir) {
    char* username = getUsername();
    char* hostname = getHostname();
    
    getcwd(curr_dir, PATH_MAX);

    char disp_dir[PATH_MAX];
    if (strcmp(curr_dir, home_dir) == 0) {
        snprintf(disp_dir, sizeof(disp_dir), "~");
    }
    else if (strncmp(curr_dir, home_dir, strlen(home_dir)) == 0) {
        snprintf(disp_dir, sizeof(disp_dir), "~%s", curr_dir + strlen(home_dir));
    }
    else {
        strcpy(disp_dir, curr_dir);
    }
    printf("<%s@%s:%s> ", username, hostname, disp_dir);

    free(username);
    free(hostname);
}