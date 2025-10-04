#include "headers.h"
#include "warp.h"

void warp(char* str, char* prevdir, char* homedir) {
    char* token = strtok(str, " \t");
    token = strtok(NULL, " \t"); // Skip the 'warp' command
    
    char oldpwd[1024];
    getcwd(oldpwd, sizeof(oldpwd));
    
    if(!token) {
        // No argument, go to home directory
        chdir(homedir);
        printf("%s\n", homedir);
    } else if(strcmp(token, "~") == 0) {
        // Go to home directory
        chdir(homedir);
        printf("%s\n", homedir);
    } else if(strcmp(token, "-") == 0) {
        // Go to previous directory
        chdir(prevdir);
        printf("%s\n", prevdir);
    } else {
        // Change to specified directory
        if(token[0] == '~') {
            // Handle paths starting with ~
            char full_path[1024];
            sprintf(full_path, "%s%s", homedir, token + 1);
            if(chdir(full_path) == 0) {
                char cwd[1024];
                getcwd(cwd, sizeof(cwd));
                printf("%s\n", cwd);
            } else {
                perror("Error");
            }
        } else {
            // Regular path
            if(chdir(token) == 0) {
                char cwd[1024];
                getcwd(cwd, sizeof(cwd));
                printf("%s\n", cwd);
            } else {
                perror("Error");
            }
        }
    }
    
    // Update previous directory
    strcpy(prevdir, oldpwd);
}