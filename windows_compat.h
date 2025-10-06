#ifndef WINDOWS_COMPAT_H_
#define WINDOWS_COMPAT_H_

#ifdef _WIN32

// Function declarations for Windows compatibility
void kill(int pid, int sig);
int setpgid(int pid, int pgid);
int WIFSTOPPED(int status);
int WIFEXITED(int status);
int WIFSIGNALED(int status);

#endif

#endif