#include "headers.h"
#include "prompt.h"

// Display prompt with username and hostname
void display_prompt(char* homedir) {
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    
    // Display path with ~ for home directory
    char display_path[1024];
    if(strncmp(cwd, homedir, strlen(homedir)) == 0) {
        strcpy(display_path, "~");
        strcat(display_path, cwd + strlen(homedir));
    } else {
        strcpy(display_path, cwd);
    }
    
    // Get username
    char username[256] = "User";
#ifdef _WIN32
    DWORD username_len = 256;
    GetUserName(username, &username_len);
#else
    getlogin_r(username, sizeof(username));
#endif
    
    // Get hostname
    char hostname[256] = "localhost";
#ifdef _WIN32
    DWORD hostname_len = 256;
    GetComputerName(hostname, &hostname_len);
#else
    gethostname(hostname, sizeof(hostname));
#endif
    
    // Display prompt
    printf("<%s@%s:%s> ", username, hostname, display_path);
}