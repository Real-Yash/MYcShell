#include "headers.h"
#include "date_cmd.h"

// Function to implement 'date' command
void date_cmd(char* str) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    
    if(tm == NULL) {
        perror("localtime");
        return;
    }
    
    char date_str[100];
    strftime(date_str, sizeof(date_str), "%Y-%m-%d", tm);
    printf("Current date: %s\n", date_str);
}