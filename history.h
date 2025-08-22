#ifndef HISTORY_H
#define HISTORY_H

void write_history(const char* filename, char** arr, int s,int e);
void display_history(char** arr, int st, int end);
int load_history(const char* filename, char** arr, int* start, int* history_count);

#endif