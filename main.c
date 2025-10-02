#include "headers.h"

// Global variables
char path[1024];
int fgpid = -1;
int ctrlzflag = 0;

int main() {
    // Initialize shell
    printf("Custom C Shell - Version 1.0\n");
    printf("Type 'exit' to exit the shell\n\n");
    
    // Get the current working directory as the shell's home directory
    char homedir[1024];
    getcwd(homedir, sizeof(homedir));
    
    // Main shell loop
    char input[1024];
    while(1) {
        printf("<CustomShell:%s> ", homedir);
        
        // Read input
        if(fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        // Remove trailing newline
        input[strcspn(input, "\n")] = '\0';
        
        // Check for exit
        if(strcmp(input, "exit") == 0) {
            break;
        }
        
        // Execute command (basic implementation)
        system(input);
    }
    
    printf("Shell exiting...\n");
    return 0;
}