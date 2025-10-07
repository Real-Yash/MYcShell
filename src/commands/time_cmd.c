#include "headers.h"
#include "time_cmd.h"

// Function to implement 'time' command
void time_cmd(char* str) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    
    if(tm == NULL) {
        perror("localtime");
        return;
    }
    
    char time_str[100];
    strftime(time_str, sizeof(time_str), "%H:%M:%S", tm);
    printf("Current time: %s\n", time_str);
}