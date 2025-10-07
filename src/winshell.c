#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <time.h>
#include <io.h>
#include <direct.h>

// Global variables to track search results
typedef struct {
    char path[1024];
    int is_file;
} SearchResult;

SearchResult g_results[1000];
int g_result_count = 0;

// Function prototypes
void display_prompt();
void execute_command(char* cmd);
void where_cmd();
void time_cmd();
void date_cmd();
void me_cmd();
void help_cmd(char* cmd);
void peek_cmd(char* cmd);
void warp_cmd(char* cmd);
void seek_cmd(char* cmd);
void search_files(const char* base_path, const char* search_name, int find_dirs, int find_files, int execute_if_single);

char current_dir[1024];
char prev_dir[1024];
char home_dir[1024];

int main() {
    char input[1024];
    
    // Initialize directories
    GetCurrentDirectory(1024, home_dir);
    strcpy(current_dir, home_dir);
    strcpy(prev_dir, home_dir);
    
    printf("MYcshell - Custom C Shell for Windows\n");
    printf("Type 'help' for available commands\n\n");
    
    while(1) {
        display_prompt();
        
        if(fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        // Remove trailing newline
        input[strcspn(input, "\n")] = '\0';
        
        // Check for exit
        if(strcmp(input, "exit") == 0) {
            break;
        }
        
        execute_command(input);
    }
    
    return 0;
}

void display_prompt() {
    // Display path with ~ for home directory
    char display_path[1024];
    if(strncmp(current_dir, home_dir, strlen(home_dir)) == 0 && 
       (current_dir[strlen(home_dir)] == '\\' || current_dir[strlen(home_dir)] == '\0')) {
        strcpy(display_path, "~");
        strcat(display_path, current_dir + strlen(home_dir));
    } else {
        strcpy(display_path, current_dir);
    }
    
    // Use "MYcshell" as the custom prompt
    printf("<MYcshell:%s> ", display_path);
}

void execute_command(char* cmd) {
    char cmd_copy[1024];
    strcpy(cmd_copy, cmd);
    
    // Split the command and arguments
    char* command = strtok(cmd_copy, " \t");
    
    if(!command) return;
    
    // Handle our custom commands
    if(strcmp(command, "where") == 0) {
        where_cmd();
    }
    else if(strcmp(command, "time") == 0) {
        time_cmd();
    }
    else if(strcmp(command, "date") == 0) {
        date_cmd();
    }
    else if(strcmp(command, "me") == 0) {
        me_cmd();
    }
    else if(strcmp(command, "help") == 0) {
        help_cmd(cmd);
    }
    else if(strcmp(command, "peek") == 0) {
        peek_cmd(cmd);
    }
    else if(strcmp(command, "warp") == 0) {
        warp_cmd(cmd);
    }
    else if(strcmp(command, "seek") == 0) {
        seek_cmd(cmd);
    }
    else {
        // Try to execute as system command
        system(cmd);
    }
}

void where_cmd() {
    printf("%s\n", current_dir);
}

void time_cmd() {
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

void date_cmd() {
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

void me_cmd() {
    char username[256];
    DWORD username_len = 256;
    GetUserName(username, &username_len);
    
    printf("Current user: %s\n", username);
}

void help_cmd(char* cmd) {
    char* token = strtok(cmd, " \t");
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
        printf("  exit       - Exit the shell\n");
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

void peek_cmd(char* cmd) {
    char path[1024];
    BOOL show_hidden = FALSE;
    BOOL show_details = FALSE;
    
    // Parse options
    char* token = strtok(cmd, " \t");
    token = strtok(NULL, " \t"); // Skip the command name
    
    // Check for options
    while(token && token[0] == '-') {
        if(strcmp(token, "-a") == 0) {
            show_hidden = TRUE;
        } else if(strcmp(token, "-l") == 0) {
            show_details = TRUE;
        } else if(strcmp(token, "-la") == 0 || strcmp(token, "-al") == 0) {
            show_hidden = TRUE;
            show_details = TRUE;
        }
        token = strtok(NULL, " \t");
    }
    
    // Get directory path
    if(token) {
        strcpy(path, token);
        if(strcmp(path, "~") == 0) {
            strcpy(path, home_dir);
        }
    } else {
        strcpy(path, current_dir);
    }
    
    // Find first file in directory
    WIN32_FIND_DATA findData;
    HANDLE hFind;
    char search_path[1024];
    sprintf(search_path, "%s\\*", path);
    
    hFind = FindFirstFile(search_path, &findData);
    if(hFind == INVALID_HANDLE_VALUE) {
        printf("Error: Directory not found\n");
        return;
    }
    
    // Loop through all files in directory
    do {
        // Skip hidden files if not showing hidden
        if(!show_hidden && (findData.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN)) {
            continue;
        }
        
        // Skip . and .. if not showing hidden
        if(!show_hidden && (strcmp(findData.cFileName, ".") == 0 || strcmp(findData.cFileName, "..") == 0)) {
            continue;
        }
        
        if(show_details) {
            // Get file attributes
            SYSTEMTIME stUTC, stLocal;
            FileTimeToSystemTime(&findData.ftLastWriteTime, &stUTC);
            SystemTimeToTzSpecificLocalTime(NULL, &stUTC, &stLocal);
            
            // Display file attributes
            printf("%c%c%c%c%c ",
                (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 'd' : '-',
                (findData.dwFileAttributes & FILE_ATTRIBUTE_READONLY) ? 'r' : '-',
                'w', // Windows doesn't track write permission separately
                (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 'x' : '-',
                (findData.dwFileAttributes & FILE_ATTRIBUTE_SYSTEM) ? 's' : '-');
            
            // File size (bytes)
            printf("%10I64d ", ((long long)findData.nFileSizeHigh << 32) + findData.nFileSizeLow);
            
            // Last modification date/time
            printf("%02d/%02d/%04d %02d:%02d:%02d ",
                stLocal.wMonth, stLocal.wDay, stLocal.wYear,
                stLocal.wHour, stLocal.wMinute, stLocal.wSecond);
        }
        
        // Display name (with colors)
        if(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 9); // Blue
            printf("%s\n", findData.cFileName);
        } else {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10); // Green
            printf("%s\n", findData.cFileName);
        }
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7); // Reset color
        
    } while(FindNextFile(hFind, &findData));
    
    FindClose(hFind);
}

void warp_cmd(char* cmd) {
    char* token = strtok(cmd, " \t");
    token = strtok(NULL, " \t"); // Skip the command name
    
    // Save current directory
    char temp_dir[1024];
    strcpy(temp_dir, current_dir);
    
    if(!token) {
        // No argument, go to home directory
        strcpy(current_dir, home_dir);
    } else if(strcmp(token, "~") == 0) {
        // Go to home directory
        strcpy(current_dir, home_dir);
    } else if(strcmp(token, "-") == 0) {
        // Go to previous directory
        strcpy(current_dir, prev_dir);
    } else {
        // Change to specified directory
        if(token[0] == '~') {
            // Handle paths starting with ~
            char full_path[1024];
            sprintf(full_path, "%s%s", home_dir, token + 1);
            if(SetCurrentDirectory(full_path)) {
                GetCurrentDirectory(1024, current_dir);
            } else {
                printf("Error: Directory not found\n");
                return;
            }
        } else {
            // Relative or absolute path
            if(SetCurrentDirectory(token)) {
                GetCurrentDirectory(1024, current_dir);
            } else {
                printf("Error: Directory not found\n");
                return;
            }
        }
    }
    
    // Update current directory in the system
    SetCurrentDirectory(current_dir);
    
    // Save previous directory
    strcpy(prev_dir, temp_dir);
    
    printf("%s\n", current_dir);
}

// Implementation of the seek command for Windows
void seek_cmd(char* cmd) {
    // Reset global result counter
    g_result_count = 0;
    
    // Parse options and arguments
    char* args[10]; // Array to store arguments
    int arg_count = 0;
    
    char* token = strtok(cmd, " \t");
    
    while (token != NULL && arg_count < 10) {
        args[arg_count++] = token;
        token = strtok(NULL, " \t");
    }
    
    if (arg_count < 2) {
        printf("Usage: seek [-d|-f] [-e] name [directory]\n");
        return;
    }
    
    // Default settings
    int find_dirs = 1;    // Search for directories by default
    int find_files = 1;   // Search for files by default
    int execute_if_single = 0;  // Don't execute by default
    
    // Parse options
    int name_index = 1; // Default position for the name argument
    
    for (int i = 1; i < arg_count && args[i][0] == '-'; i++) {
        if (strcmp(args[i], "-d") == 0) {
            find_dirs = 1;
            find_files = 0;
            name_index++;
        }
        else if (strcmp(args[i], "-f") == 0) {
            find_dirs = 0;
            find_files = 1;
            name_index++;
        }
        else if (strcmp(args[i], "-e") == 0) {
            execute_if_single = 1;
            name_index++;
        }
        else {
            printf("Unknown option: %s\n", args[i]);
            return;
        }
    }
    
    // Check if we have a search name
    if (name_index >= arg_count) {
        printf("Error: Missing search name\n");
        return;
    }
    
    char search_name[256];
    strcpy(search_name, args[name_index]);
    
    // Check if we have a directory to search in
    char search_dir[1024];
    if (name_index + 1 < arg_count) {
        // Directory specified
        if (strcmp(args[name_index + 1], "~") == 0) {
            // Home directory
            strcpy(search_dir, home_dir);
        }
        else if (args[name_index + 1][0] == '~') {
            // Path relative to home
            sprintf(search_dir, "%s%s", home_dir, args[name_index + 1] + 1);
        }
        else {
            // Normal path
            strcpy(search_dir, args[name_index + 1]);
        }
    }
    else {
        // Use current directory
        GetCurrentDirectory(sizeof(search_dir), search_dir);
    }
    
    // Start the search
    search_files(search_dir, search_name, find_dirs, find_files, execute_if_single);
}

// Function to search for files and directories
void search_files(const char* base_path, const char* search_name, int find_dirs, int find_files, int execute_if_single) {
    char path[1024];
    WIN32_FIND_DATA find_data;
    HANDLE find_handle;
    
    // Format the search path
    sprintf(path, "%s\\*", base_path);
    
    // Start finding
    find_handle = FindFirstFile(path, &find_data);
    
    if (find_handle == INVALID_HANDLE_VALUE) {
        return;
    }
    
    do {
        // Skip "." and ".." entries
        if (strcmp(find_data.cFileName, ".") == 0 || strcmp(find_data.cFileName, "..") == 0) {
            continue;
        }
        
        // Check if it's a directory or file
        int is_dir = (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        
        // Create full path
        char full_path[1024];
        sprintf(full_path, "%s\\%s", base_path, find_data.cFileName);
        
        // Check for name match
        if (strcmp(find_data.cFileName, search_name) == 0) {
            // Found a match!
            if ((is_dir && find_dirs) || (!is_dir && find_files)) {
                // Save the result
                strcpy(g_results[g_result_count].path, full_path);
                g_results[g_result_count].is_file = !is_dir;
                g_result_count++;
            }
        }
        
        // If it's a directory, recursively search inside it
        if (is_dir) {
            search_files(full_path, search_name, find_dirs, find_files, execute_if_single);
        }
        
    } while (FindNextFile(find_handle, &find_data) && g_result_count < 1000);
    
    FindClose(find_handle);
    
    // Only process results at top level call
    if (strcmp(base_path, current_dir) == 0) {
        // Execute if single match and -e flag
        if (g_result_count == 1 && execute_if_single) {
            if (g_results[0].is_file) {
                // It's a file, try to execute it
                printf("Executing file: %s\n", g_results[0].path);
                ShellExecute(NULL, "open", g_results[0].path, NULL, NULL, SW_SHOW);
            } else {
                // It's a directory, change to it
                printf("Changing to directory: %s\n", g_results[0].path);
                SetCurrentDirectory(g_results[0].path);
                GetCurrentDirectory(1024, current_dir);
                printf("%s\n", current_dir);
            }
        } 
        // Otherwise print all matches
        else if (g_result_count > 0) {
            printf("Found %d match%s:\n", g_result_count, g_result_count > 1 ? "es" : "");
            
            for (int i = 0; i < g_result_count; i++) {
                // Extract the relative path for display
                char* rel_path = g_results[i].path;
                if (strncmp(g_results[i].path, current_dir, strlen(current_dir)) == 0) {
                    rel_path = g_results[i].path + strlen(current_dir);
                    if (*rel_path == '\\') rel_path++; // Skip leading backslash
                }
                
                if (g_results[i].is_file) {
                    // Print files in green
                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10); // Green
                } else {
                    // Print directories in blue
                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 9);  // Blue
                }
                printf("%s\n", rel_path);
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);  // Reset color
            }
        } else {
            printf("No matches found for '%s'\n", search_name);
        }
        
        // Reset result count for next search
        g_result_count = 0;
    }
}