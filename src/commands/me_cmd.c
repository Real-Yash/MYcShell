#include "headers.h"
#include "me_cmd.h"

// Function to implement 'me' command - prints username
void me_cmd(char* str) {
    char *username = getenv("USERNAME");
    if (username == NULL) {
        username = getenv("USER"); 
    }
    if (username == NULL) {
        username = "Unknown";
    }
    
    printf("Current user: %s\n", username);
}