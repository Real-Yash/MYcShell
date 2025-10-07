#include "headers.h"
#include "seek.h"

// Results storage
typedef struct {
    char path[1024];
    int is_directory;
} SearchResult;

SearchResult results[1000];
int result_count = 0;

// Forward declaration
void search_directory(const char* base_path, const char* search_name, int find_dirs, int find_files);

void seek(char* str, char* prevdir, char* homedir) {
    // Reset result counter
    result_count = 0;
    
    // Parse options and arguments
    char* token = strtok(str, " \t");
    token = strtok(NULL, " \t"); // Skip "seek"
    
    int find_dirs = 1; // Search for directories by default
    int find_files = 1; // Search for files by default
    int execute_if_single = 0; // Don't execute by default
    
    // Parse options
    while(token && token[0] == '-') {
        if(strcmp(token, "-d") == 0) {
            find_dirs = 1;
            find_files = 0;
        } else if(strcmp(token, "-f") == 0) {
            find_dirs = 0;
            find_files = 1;
        } else if(strcmp(token, "-e") == 0) {
            execute_if_single = 1;
        } else {
            printf("Unknown option: %s\n", token);
            return;
        }
        token = strtok(NULL, " \t");
    }
    
    // Check if we have a search name
    if(!token) {
        printf("Error: Missing search name\n");
        printf("Usage: seek [-d|-f] [-e] name [directory]\n");
        return;
    }
    
    char search_name[256];
    strcpy(search_name, token);
    
    // Check if we have a directory to search in
    char search_dir[1024];
    token = strtok(NULL, " \t");
    
    if(token) {
        if(strcmp(token, "~") == 0) {
            strcpy(search_dir, homedir);
        } else if(token[0] == '~' && (token[1] == '/' || token[1] == '\\')) {
            sprintf(search_dir, "%s%s", homedir, token + 1);
        } else {
            strcpy(search_dir, token);
        }
    } else {
        // Use current directory
        getcwd(search_dir, sizeof(search_dir));
    }
    
    // Perform the search
    search_directory(search_dir, search_name, find_dirs, find_files);
    
    // Handle search results
    if(result_count == 1 && execute_if_single) {
        // Execute or change directory if only one match found
        if(results[0].is_directory) {
            printf("Changing directory to: %s\n", results[0].path);
            if(chdir(results[0].path) == 0) {
                getcwd(search_dir, sizeof(search_dir));
                printf("%s\n", search_dir);
            } else {
                perror("Error");
            }
        } else {
            printf("Executing file: %s\n", results[0].path);
#ifdef _WIN32
            // On Windows, use ShellExecute
            ShellExecute(NULL, "open", results[0].path, NULL, NULL, SW_SHOW);
#else
            // On Unix, use system
            char cmd[1024 + 6];
            sprintf(cmd, "open \"%s\"", results[0].path);
            system(cmd);
#endif
        }
    } else if(result_count > 0) {
        // Display all matches
        printf("Found %d match%s:\n", result_count, result_count > 1 ? "es" : "");
        
        for(int i = 0; i < result_count; i++) {
            // Get relative path for display
            char relative_path[1024];
            
            // Try to make the path relative to the search directory
            if(strncmp(results[i].path, search_dir, strlen(search_dir)) == 0) {
                strcpy(relative_path, results[i].path + strlen(search_dir));
                // Remove leading slash or backslash
                if(relative_path[0] == '/' || relative_path[0] == '\\') {
                    memmove(relative_path, relative_path + 1, strlen(relative_path));
                }
                if(strlen(relative_path) == 0) {
                    strcpy(relative_path, search_name);
                }
            } else {
                strcpy(relative_path, results[i].path);
            }
            
            // Print with color based on type
            if(results[i].is_directory) {
                printf("%s%s%s\n", ANSI_COLOR_BLUE, relative_path, ANSI_COLOR_RESET);
            } else {
                printf("%s\n", relative_path);
            }
        }
    } else {
        printf("No matches found for '%s'\n", search_name);
    }
}

void search_directory(const char* base_path, const char* search_name, int find_dirs, int find_files) {
#ifdef _WIN32
    char search_path[1024];
    WIN32_FIND_DATA find_data;
    sprintf(search_path, "%s\\*", base_path);
    
    HANDLE find_handle = FindFirstFile(search_path, &find_data);
    if(find_handle == INVALID_HANDLE_VALUE) {
        return;
    }
    
    do {
        // Skip "." and ".."
        if(strcmp(find_data.cFileName, ".") == 0 || strcmp(find_data.cFileName, "..") == 0) {
            continue;
        }
        
        // Create full path
        char full_path[1024];
        sprintf(full_path, "%s\\%s", base_path, find_data.cFileName);
        
        // Check if it's a directory
        int is_dir = (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        
        // Check if it matches
        if(strcmp(find_data.cFileName, search_name) == 0) {
            if((is_dir && find_dirs) || (!is_dir && find_files)) {
                // Store the result if we haven't hit the limit
                if(result_count < 1000) {
                    strcpy(results[result_count].path, full_path);
                    results[result_count].is_directory = is_dir;
                    result_count++;
                }
            }
        }
        
        // Recursively search subdirectories
        if(is_dir) {
            search_directory(full_path, search_name, find_dirs, find_files);
        }
    } while(FindNextFile(find_handle, &find_data) && result_count < 1000);
    
    FindClose(find_handle);
#else
    DIR* dir = opendir(base_path);
    if(!dir) {
        return;
    }
    
    struct dirent* entry;
    while((entry = readdir(dir)) != NULL && result_count < 1000) {
        // Skip "." and ".."
        if(strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        
        // Create full path
        char full_path[1024];
        sprintf(full_path, "%s/%s", base_path, entry->d_name);
        
        // Get file status
        struct stat file_stat;
        if(stat(full_path, &file_stat) < 0) {
            continue;
        }
        
        // Check if it's a directory
        int is_dir = S_ISDIR(file_stat.st_mode);
        
        // Check if it matches
        if(strcmp(entry->d_name, search_name) == 0) {
            if((is_dir && find_dirs) || (!is_dir && find_files)) {
                // Store the result if we haven't hit the limit
                strcpy(results[result_count].path, full_path);
                results[result_count].is_directory = is_dir;
                result_count++;
            }
        }
        
        // Recursively search subdirectories
        if(is_dir) {
            search_directory(full_path, search_name, find_dirs, find_files);
        }
    }
    
    closedir(dir);
#endif
}