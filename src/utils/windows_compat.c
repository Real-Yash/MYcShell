#include "headers.h"

#ifdef _WIN32

// Use system gethostname instead

// Windows implementation of kill
void kill(int pid, int sig) {
    if (pid <= 0) return;
    
    HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, pid);
    if (hProcess != NULL) {
        TerminateProcess(hProcess, 0);
        CloseHandle(hProcess);
    }
}

// Windows implementation of setpgid
int setpgid(int pid, int pgid) {
    // Not meaningful on Windows, just return success
    return 0;
}

// Windows implementation of status check macros
int WIFSTOPPED(int status) {
    return 0;  // Just return false in Windows
}

int WIFEXITED(int status) {
    return 1;  // Assume process exited normally
}

int WIFSIGNALED(int status) {
    return 0;  // Assume not terminated by signal
}

#endif