#include "headers.h"
#include "prompt.h"
#include "ioredirection_pipe.h"
#include "peek.h"
#include "warp.h"
#include "queue.h"
#include "seek.h"
#include "proclore.h"

// Global variables
char path[1024];
int fgpid = -1;
int ctrlzflag = 0;

struct allprocesses {
    char procid[100];
    char procname[100];    
    int flag;
};

int main() {
    // Initialize shell
    printf("Custom C Shell - Version 1.0\n");
    printf("Type 'exit' to exit the shell\n\n");
    
    // Get the current working directory as the shell's home directory
    char homedir[1024];
    getcwd(homedir, sizeof(homedir));
    
    // Initialize history file path
    sprintf(path, "%s/history.txt", homedir);
    
    // Process tracking arrays
    struct allprocesses procarr[1024]; // Background processes
    int numprocess = 0;
    struct allprocesses procarract[1024]; // Active processes
    int numprocessact = 0;
    
    // Previous directory for 'cd -' functionality
    char prevdir[1024];
    strcpy(prevdir, homedir);
    
    // Main shell loop
    char input[1024];
    while(1) {
        // Display the prompt
        display_prompt(homedir);
        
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
        
        // Parse and execute input
        if(strlen(input) > 0) {
            // Check for I/O redirection or pipes
            if(strstr(input, "|")) {
                // Handle pipes
                char* commands[64];
                int cmd_count = 0;
                
                char* token = strtok(input, "|");
                while(token != NULL && cmd_count < 64) {
                    commands[cmd_count++] = token;
                    token = strtok(NULL, "|");
                }
                
                io_pipe_handling(commands, cmd_count, procarr, &numprocess, procarract, &numprocessact, prevdir, homedir);
            } else if(strstr(input, "<") || strstr(input, ">")) {
                // Handle I/O redirection
                int save_stdout = io_redirect(input);
                
                // Execute the command part without redirection symbols
                char cmd_only[1024];
                strcpy(cmd_only, input);
                char* redirect = strstr(cmd_only, "<");
                if(!redirect) redirect = strstr(cmd_only, ">");
                if(redirect) *redirect = '\0';
                
                system(cmd_only);
                
                // Restore stdout if needed
                if(save_stdout >= 0) {
                    dup2(save_stdout, STDOUT_FILENO);
                    close(save_stdout);
                }
            } else {
                // Check for our custom commands
                if(strncmp(input, "peek", 4) == 0) {
                    peek(input, prevdir, homedir);
                } else if(strncmp(input, "warp", 4) == 0) {
                    warp(input, prevdir, homedir);
                } else if(strncmp(input, "seek", 4) == 0) {
                    seek(input, prevdir, homedir);
                } else if(strncmp(input, "proclore", 8) == 0) {
                    proclore(input);
                } else {
                    // Execute regular command
                    system(input);
                }
            }
        }
    }
    
    printf("Shell exiting...\n");
    return 0;
}