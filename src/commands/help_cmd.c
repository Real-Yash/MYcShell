#include "headers.h"
#include "help_cmd.h"

// Function to implement 'help' command - shows available commands and help
void help_cmd(char* str) {
    char* token = strtok(str, " \t");
    token = strtok(NULL, " \t"); // Get command after "help"
    
    if (token == NULL) {
        // General help
        printf("Available commands:\n");
        printf("  peek       - List files (similar to ls)\n");
        printf("  warp       - Change directory (similar to cd)\n");
        printf("  seek       - Search for files\n");
        printf("  where      - Print current directory\n");
        printf("  time       - Display current time\n");
        printf("  date       - Display current date\n");
        printf("  me         - Display current username\n");
        printf("  help       - Display this help message\n");
        printf("  help <cmd> - Display help for specific command\n");
        printf("  proclore   - Display process information\n");
        printf("  activities - Show running background processes\n");
        printf("  pastevents - Show command history\n");
        return;
    }
    
    // Command-specific help
    if (strcmp(token, "peek") == 0) {
        printf("peek [options] [directory] - List contents of a directory\n");
        printf("  -l  - Display detailed information\n");
        printf("  -a  - Show hidden files\n");
    }
    else if (strcmp(token, "warp") == 0) {
        printf("warp [directory] - Change current directory\n");
        printf("  ~   - Change to home directory\n");
        printf("  -   - Change to previous directory\n");
        printf("  ..  - Change to parent directory\n");
    }
    else if (strcmp(token, "seek") == 0) {
        printf("seek [options] name [directory] - Search for files/directories\n");
        printf("  -d  - Only look for directories\n");
        printf("  -f  - Only look for files\n");
        printf("  -e  - Execute file or change to directory if only one match is found\n");
    }
    else if (strcmp(token, "where") == 0) {
        printf("where - Display current working directory\n");
    }
    else if (strcmp(token, "time") == 0) {
        printf("time - Display current time\n");
    }
    else if (strcmp(token, "date") == 0) {
        printf("date - Display current date\n");
    }
    else if (strcmp(token, "me") == 0) {
        printf("me - Display current username\n");
    }
    else if (strcmp(token, "help") == 0) {
        printf("help [command] - Display help information\n");
        printf("  With no arguments, shows list of available commands\n");
        printf("  With a command name, shows help for that command\n");
    }
    else {
        printf("No help available for '%s'\n", token);
    }
}