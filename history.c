#include <stdio.h>
#include <unistd.h>
#include <pwd.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "history.h"

void write_history(const char* filename, char** arr, int s,int e) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }
    for (int i = s; i != e; i=(i+1)%21) {
        fprintf(file, "%s\n", arr[i]);
    }
    fclose(file);
}

int load_history(const char* filename, char** arr, int* start, int* history_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        *history_count = 0;
        *start = 0;
        return 0;
    }
    int count = 0;
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = '\0';
        strcpy(arr[*history_count], line);
        *history_count = (*history_count + 1) % 21;
        if (*history_count == *start) {
            *start = (*start + 1) % 21;
        }
        count++;
    }
    fclose(file);
    return count;
}


void display_history(char** arr, int st, int end) {
    int count = 0;
    int total;
    if(end >= st){
        total = end - st;
    }
    else{
        total = 21 - st + end;
    }
    int start;
    if(total > 10){
        start = (end + 11) % 21; 
    }
    else{
        start = st;
    }
    for (int i = start; count < 10 && i != end; i = (i + 1) % 21) {
        printf("%s\n", arr[i]);
        count++;
    }
}
