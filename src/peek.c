#include "headers.h"
#include "peek.h"

void peek(char* str, char* prevdir, char* homedir) {
    char path[1024];
    char* options = NULL;
    int l_flag = 0, a_flag = 0;
    
    // Parse the command string
    char* token = strtok(str, " \t");
    if(token && strcmp(token, "peek") == 0) {
        // Check for options
        token = strtok(NULL, " \t");
        if(token && token[0] == '-') {
            options = token;
            if(strstr(options, "l")) l_flag = 1;
            if(strstr(options, "a")) a_flag = 1;
            token = strtok(NULL, " \t"); // Get path if it exists
        }
    }
    
    // Determine the path
    if(token) {
        if(strcmp(token, "~") == 0) {
            strcpy(path, homedir);
        } else if(strcmp(token, "-") == 0) {
            strcpy(path, prevdir);
        } else if(strncmp(token, "~/", 2) == 0) {
            sprintf(path, "%s/%s", homedir, token + 2);
        } else {
            strcpy(path, token);
        }
    } else {
        getcwd(path, sizeof(path));
    }
    
    // Open the directory
#ifdef _WIN32
    WIN32_FIND_DATA findData;
    HANDLE hFind;
    char search_path[1024];
    sprintf(search_path, "%s\\*", path);
    
    hFind = FindFirstFile(search_path, &findData);
    if(hFind == INVALID_HANDLE_VALUE) {
        printf("Error: Cannot access '%s': No such file or directory\n", path);
        return;
    }
    
    do {
        // Skip hidden files if not showing hidden
        if(!a_flag && (findData.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN)) {
            continue;
        }
        
        // Skip . and .. if not showing hidden
        if(!a_flag && (strcmp(findData.cFileName, ".") == 0 || strcmp(findData.cFileName, "..") == 0)) {
            continue;
        }
        
        if(l_flag) {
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
            
            // File size
            printf("%10I64d ", ((long long)findData.nFileSizeHigh << 32) + findData.nFileSizeLow);
            
            // Last modification date/time
            printf("%02d/%02d/%04d %02d:%02d:%02d ",
                stLocal.wMonth, stLocal.wDay, stLocal.wYear,
                stLocal.wHour, stLocal.wMinute, stLocal.wSecond);
        }
        
        // Display name (with colors)
        if(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            printf("%s%s%s\n", ANSI_COLOR_BLUE, findData.cFileName, ANSI_COLOR_RESET);
        } else {
            printf("%s\n", findData.cFileName);
        }
    } while(FindNextFile(hFind, &findData));
    
    FindClose(hFind);
#else
    DIR* dir = opendir(path);
    if(!dir) {
        printf("Error: Cannot access '%s': No such file or directory\n", path);
        return;
    }
    
    struct dirent* entry;
    while((entry = readdir(dir)) != NULL) {
        // Skip hidden files if not showing hidden
        if(!a_flag && entry->d_name[0] == '.') {
            continue;
        }
        
        // Get file status
        char full_path[1024];
        sprintf(full_path, "%s/%s", path, entry->d_name);
        struct stat file_stat;
        if(stat(full_path, &file_stat) < 0) {
            continue;
        }
        
        if(l_flag) {
            // File permissions
            printf("%c%c%c%c%c%c%c%c%c%c ",
                S_ISDIR(file_stat.st_mode) ? 'd' : '-',
                (file_stat.st_mode & S_IRUSR) ? 'r' : '-',
                (file_stat.st_mode & S_IWUSR) ? 'w' : '-',
                (file_stat.st_mode & S_IXUSR) ? 'x' : '-',
                (file_stat.st_mode & S_IRGRP) ? 'r' : '-',
                (file_stat.st_mode & S_IWGRP) ? 'w' : '-',
                (file_stat.st_mode & S_IXGRP) ? 'x' : '-',
                (file_stat.st_mode & S_IROTH) ? 'r' : '-',
                (file_stat.st_mode & S_IWOTH) ? 'w' : '-',
                (file_stat.st_mode & S_IXOTH) ? 'x' : '-');
            
            // File size
            printf("%10lld ", (long long)file_stat.st_size);
            
            // Last modification time
            struct tm* mod_time = localtime(&file_stat.st_mtime);
            char time_str[20];
            strftime(time_str, sizeof(time_str), "%b %d %H:%M", mod_time);
            printf("%s ", time_str);
        }
        
        // Display name (with colors)
        if(S_ISDIR(file_stat.st_mode)) {
            printf("%s%s%s\n", ANSI_COLOR_BLUE, entry->d_name, ANSI_COLOR_RESET);
        } else if(file_stat.st_mode & S_IXUSR) {
            printf("%s%s%s\n", ANSI_COLOR_GREEN, entry->d_name, ANSI_COLOR_RESET);
        } else {
            printf("%s\n", entry->d_name);
        }
    }
    
    closedir(dir);
#endif
}