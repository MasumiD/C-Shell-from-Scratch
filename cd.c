#include <stdio.h>
#include <unistd.h>
#include <pwd.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "cd.h"

void cd(char* argv[], char* curr_dir, char* prev_dir, char* home_dir) {
    // printf("%s\n",argv[1]);
    if(argv[1] == NULL){
        // cd : go to the home directory
        strcpy(prev_dir, curr_dir);
        strcpy(curr_dir, home_dir);
        chdir(curr_dir);
    } else if (strcmp(argv[1], "..") == 0) {
        // cd .. : go up one directory
        strcpy(prev_dir, curr_dir);
        chdir("..");
        getcwd(curr_dir, PATH_MAX);
    } else if (strcmp(argv[1], "-") == 0) {
        // cd - : go to the previous directory
        printf("%s\n", prev_dir);
        char temp[PATH_MAX];
        strcpy(temp, curr_dir);
        strcpy(curr_dir, prev_dir);
        strcpy(prev_dir, temp);
        chdir(curr_dir);
    } else if (strcmp(argv[1], "~") == 0) {
        // cd ~ : go to the home directory
        strcpy(prev_dir, curr_dir);
        strcpy(curr_dir, home_dir);
        chdir(curr_dir);
    } else if (argv[2] != NULL) {
        // cd with more than one argument: error
        fprintf(stderr, "cd: too many arguments\n");
    } else{
        char temp[PATH_MAX];
        strcpy(temp,curr_dir);
        char additional_path[PATH_MAX];
        strcpy(additional_path,"/");
        strcat(additional_path,argv[1]);
        strcat(curr_dir, additional_path);
        if (chdir(curr_dir) == 0) {
            // cd with one argument: change to the specified directory
            strcpy(prev_dir, temp);
            getcwd(curr_dir, PATH_MAX);
            // printf("curr_dir: %s\n",curr_dir);
        }
        else {
            perror("cd");
        }
    } 
}