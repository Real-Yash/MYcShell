#include "headers.h"#include "headers.h"

#include "help_cmd.h"#include "help_cmd.h"



// Function to implement 'help' command// Function to implement 'help' command - shows available commands and help

void help_cmd(char* str) {void help_cmd(char* str) {

    // Check if a specific command is requested    char* token = strtok(str, " \t");

    char command[256] = {0};    token = strtok(NULL, " \t"); // Get command after "help"

        

    if (sscanf(str, "help %255s", command) == 1) {    if (token == NULL) {

        // Display help for specific command        // General help

        if (strcmp(command, "peek") == 0) {        printf("Available commands:\n");

            printf("peek [options] [directory] - List contents of a directory\n");        printf("  peek       - List files (similar to ls)\n");

            printf("  -l  - Display detailed information\n");        printf("  warp       - Change directory (similar to cd)\n");

            printf("  -a  - Show hidden files\n");        printf("  seek       - Search for files\n");

        } else if (strcmp(command, "warp") == 0) {        printf("  where      - Print current directory\n");

            printf("warp [directory] - Change current directory\n");        printf("  time       - Display current time\n");

            printf("  ~   - Home directory\n");        printf("  date       - Display current date\n");

            printf("  -   - Previous directory\n");        printf("  me         - Display current username\n");

            printf("  ..  - Parent directory\n");        printf("  help       - Display this help message\n");

        } else if (strcmp(command, "seek") == 0) {        printf("  help <cmd> - Display help for specific command\n");

            printf("seek [options] <name> [directory] - Search for files or directories\n");        printf("  proclore   - Display process information\n");

            printf("  -d  - Only search for directories\n");        printf("  activities - Show running background processes\n");

            printf("  -f  - Only search for files\n");        printf("  pastevents - Show command history\n");

            printf("  -e  - Execute/change directory if a single match is found\n");        return;

        } else if (strcmp(command, "where") == 0) {    }

            printf("where - Display current working directory\n");    

        } else if (strcmp(command, "time") == 0) {    // Command-specific help

            printf("time - Display current system time\n");    if (strcmp(token, "peek") == 0) {

        } else if (strcmp(command, "date") == 0) {        printf("peek [options] [directory] - List contents of a directory\n");

            printf("date - Display current system date\n");        printf("  -l  - Display detailed information\n");

        } else if (strcmp(command, "me") == 0) {        printf("  -a  - Show hidden files\n");

            printf("me - Display current username\n");    }

        } else {    else if (strcmp(token, "warp") == 0) {

            printf("Unknown command: %s\n", command);        printf("warp [directory] - Change current directory\n");

        }        printf("  ~   - Change to home directory\n");

    } else {        printf("  -   - Change to previous directory\n");

        // Display general help        printf("  ..  - Change to parent directory\n");

        printf("Available commands:\n");    }

        printf("  peek       - List files (similar to ls)\n");    else if (strcmp(token, "seek") == 0) {

        printf("  warp       - Change directory (similar to cd)\n");        printf("seek [options] name [directory] - Search for files/directories\n");

        printf("  seek       - Search for files\n");        printf("  -d  - Only look for directories\n");

        printf("  where      - Print current directory\n");        printf("  -f  - Only look for files\n");

        printf("  time       - Display current time\n");        printf("  -e  - Execute file or change to directory if only one match is found\n");

        printf("  date       - Display current date\n");    }

        printf("  me         - Display current username\n");    else if (strcmp(token, "where") == 0) {

        printf("  help       - Display this help message\n");        printf("where - Display current working directory\n");

        printf("  help <cmd> - Display help for specific command\n");    }

        printf("  exit       - Exit the shell\n");    else if (strcmp(token, "time") == 0) {

    }        printf("time - Display current time\n");

}    }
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