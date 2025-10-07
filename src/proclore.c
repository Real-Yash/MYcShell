#include "headers.h"
#include "proclore.h"

void proclore(char* str) {
    char* token = strtok(str, " \t");
    token = strtok(NULL, " \t"); // Skip "proclore" command
    
    int pid;
    if(token) {
        pid = atoi(token);
    } else {
#ifdef _WIN32
        pid = GetCurrentProcessId();
#else
        pid = getpid();
#endif
    }
    
#ifdef _WIN32
    // Windows implementation
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if(hProcess == NULL) {
        printf("Error: Process with pid %d not found\n", pid);
        return;
    }
    
    // Process status
    char status[10] = "R"; // Default to running
    DWORD exitCode;
    if(GetExitCodeProcess(hProcess, &exitCode)) {
        if(exitCode != STILL_ACTIVE) {
            strcpy(status, "Z"); // Zombie
        }
    }
    
    // Add + if process is in foreground
    if(pid == fgpid) {
        strcat(status, "+");
    }
    
    // Process group
    DWORD processGroup = 0; // Windows doesn't have process groups like Unix
    
    // Virtual memory
    PROCESS_MEMORY_COUNTERS pmc;
    if(GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc))) {
        // Get executable path
        char execPath[MAX_PATH];
        DWORD pathLen = MAX_PATH;
        if(QueryFullProcessImageName(hProcess, 0, execPath, &pathLen)) {
            printf("pid : %d\n", pid);
            printf("process status : %s\n", status);
            printf("Process Group : %d\n", processGroup);
            printf("Virtual memory : %lld\n", pmc.WorkingSetSize);
            printf("executable path : %s\n", execPath);
        } else {
            printf("Error retrieving executable path\n");
        }
    } else {
        printf("Error retrieving memory information\n");
    }
    
    CloseHandle(hProcess);
#else
    // Unix implementation
    char proc_path[50];
    sprintf(proc_path, "/proc/%d/stat", pid);
    
    FILE* fp = fopen(proc_path, "r");
    if(!fp) {
        printf("Error: Process with pid %d not found\n", pid);
        return;
    }
    
    char status;
    int pgrp;
    unsigned long vsize;
    char comm[256];
    
    // Read from /proc/<pid>/stat
    fscanf(fp, "%*d %s %c %*d %d %*d %*d %*d %*u %*u %*u %*u %*u %*u %*u %*d %*d %*d %*d %*d %*d %*u %lu", 
           comm, &status, &pgrp, &vsize);
    fclose(fp);
    
    // Get executable path
    char exec_path[256];
    sprintf(proc_path, "/proc/%d/exe", pid);
    int len = readlink(proc_path, exec_path, sizeof(exec_path) - 1);
    if(len != -1) {
        exec_path[len] = '\0';
    } else {
        strcpy(exec_path, "Unknown");
    }
    
    // Convert status to readable format
    char status_str[10];
    switch(status) {
        case 'R': strcpy(status_str, "R"); break;  // Running
        case 'S': strcpy(status_str, "S"); break;  // Sleeping
        case 'Z': strcpy(status_str, "Z"); break;  // Zombie
        default:  strcpy(status_str, "?"); break;  // Unknown
    }
    
    // Add + if process is in foreground
    if(pid == fgpid) {
        strcat(status_str, "+");
    }
    
    printf("pid : %d\n", pid);
    printf("process status : %s\n", status_str);
    printf("Process Group : %d\n", pgrp);
    printf("Virtual memory : %lu\n", vsize);
    printf("executable path : %s\n", exec_path);
#endif
}