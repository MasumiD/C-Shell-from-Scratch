#include <stdio.h>
#include <unistd.h>
#include <pwd.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "pwd.h"
#include "display.h"
#include "history.h"
#include "echo.h"
#include "cd.h"

void tokenize_input(char* input, char* tokens[], int* token_count) {
    int in_quotes = 0;
    char* token_start = NULL;
    *token_count = 0;

    for (char* ptr = input; *ptr != '\0'; ptr++) {
        if (*ptr == '"') {
            in_quotes = !in_quotes;
            if (in_quotes) {
                token_start = ptr + 1;
            } else {
                *ptr = '\0';
                tokens[(*token_count)++] = token_start;
                token_start = NULL;
            }
        } else if (isspace(*ptr) && !in_quotes) {
            if (token_start != NULL) {
                *ptr = '\0';
                tokens[(*token_count)++] = token_start;
                token_start = NULL;
            }
        } else if (!isspace(*ptr) && token_start == NULL) {
            token_start = ptr;
        }
    }
    if (token_start != NULL) {
        tokens[(*token_count)++] = token_start;
    }
}

void run_shell() {
    char input[MAX_INPUT];
    char* curr_dir = (char*)malloc(PATH_MAX * sizeof(char));
    char* home_dir = (char*)malloc(PATH_MAX * sizeof(char));
    char* prev_dir = (char*)malloc(PATH_MAX * sizeof(char));
    char* temp_dir = (char*)malloc(PATH_MAX * sizeof(char));
    temp_dir = getcwd(curr_dir, PATH_MAX);
    strcpy(home_dir, temp_dir);
    strcpy(curr_dir, home_dir);
    strcpy(prev_dir, curr_dir);
    // chdir(curr_dir);

    char* history[21];
    for (int i = 0; i < 21; i++) {
        history[i] = (char *)malloc(1024 * sizeof(char));
    }
    int start = 0;
    int history_count = 0;
    char currdir[1024];
    getcwd(currdir,sizeof(currdir));
    char tempstr[1024];
    strcpy(tempstr,currdir);
    strcat(tempstr,"/history.txt");
    char * filename=tempstr;

    load_history(filename, history, &start, &history_count);
    // curr_dir = getcwd(curr_dir, PATH_MAX);
    // printf("dsgbd    %s\n",curr_dir);

    while (1) {
        display(curr_dir, home_dir);
        if (fgets(input, MAX_INPUT, stdin) == NULL) {
            perror("fgets error");
            continue;
        }
        input[strcspn(input, "\n")] = 0;
        if(start != history_count){
            if(strcmp(history[(history_count-1+21)%21],input) != 0){
                strcpy(history[history_count],input); history_count = (history_count+1)%21;
                if(history_count==start) start = (start+1) % 21;
            }
        }
        
        write_history(filename,history,start,history_count);
        char* argv[MAX_INPUT / 2 + 1];
        int argc = 0;
        tokenize_input(input, argv, &argc);
        argv[argc] = NULL;
        if (argc > 0 && strcmp(argv[0], "exit") == 0) {
            break;
        }
        if (argc > 0 && strcmp(argv[0], "echo") == 0) {
            echo(argc, argv);
        } else if (argc > 0 && strcmp(argv[0], "cd") == 0) {
            cd(argv, curr_dir, prev_dir, home_dir);
        } else if (argc > 0 && strcmp(argv[0], "pwd") == 0) {
            pwd(curr_dir);
        } else if (strcmp(argv[0], "history") == 0) {
            display_history(history,start,history_count);
        } else if (argc > 0) {
            printf("Command not found: %s\n", argv[0]);
        }
        // printf("current directory: %s\n",curr_dir);
    }
    free(curr_dir);
    free(home_dir);
    free(prev_dir);
}

int main(int argc, char* argv[]){
    run_shell();
    return 0;
}