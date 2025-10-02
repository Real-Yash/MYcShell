#ifndef HEADERS_H_#ifndef HEADERS_H_

#define HEADERS_H_#define HEADERS_H_



#include <stdio.h>#include <stdio.h>

#include <stdlib.h>#include <stdlib.h>

#include <stdbool.h>#include <stdbool.h>

#include <string.h>#include <string.h>

#include <time.h>#include <time.h>

#include <signal.h>#include <signal.h>

#include <fcntl.h>#include <fcntl.h>



#ifdef _WIN32#ifdef _WIN32

    // Windows-specific headers    // Windows-specific headers

    #include <windows.h>    #include <windows.h>

    #include <io.h>    #include <io.h>

    #include <process.h>    #include <process.h>

    #include <direct.h>    #include <direct.h>

    #include <winsock2.h>    #include <winsock2.h>

    #include <ws2tcpip.h>    #include <ws2tcpip.h>

        

    // Windows replacements for Unix functions    // Windows replacements for Unix functions

    #define getcwd _getcwd    #define getcwd _getcwd

    #define chdir _chdir    #define chdir _chdir

    #define sleep(x) Sleep((x)*1000)    #define sleep(x) Sleep((x)*1000)

    #define close _close    #define close _close

    #define read _read    #define read _read

    #define write _write    #define write _write

    #define dup _dup    #define dup _dup

    #define dup2 _dup2    #define dup2 _dup2

    #define STDIN_FILENO 0    #define STDIN_FILENO 0

    #define STDOUT_FILENO 1    #define STDOUT_FILENO 1

    #define STDERR_FILENO 2    #define STDERR_FILENO 2

#else    #define fork() -1 // Will be properly handled

    // Unix headers    #define waitpid(pid, status, options) -1 // Will be properly handled

    #include <unistd.h>    #define SIGINT 2

    #include <sys/types.h>    #define SIGTSTP 20

    #include <sys/wait.h>    #define WUNTRACED 0

    #include <dirent.h>    #define WNOHANG 0

    #include <sys/stat.h>    

    #include <pwd.h>    typedef int pid_t;

    #include <grp.h>    

    #include <netdb.h>    // Function prototypes for our Windows replacements

    #include <arpa/inet.h>    void kill(int pid, int sig);

    #include <termios.h>    int setpgid(int pid, int pgid);

#endif    int WIFSTOPPED(int status);

    int WIFEXITED(int status);

// Common defines    int WIFSIGNALED(int status);

#define ANSI_COLOR_RED     "\x1b[31m"#else

#define ANSI_COLOR_GREEN   "\x1b[32m"    // Unix headers

#define ANSI_COLOR_YELLOW  "\x1b[33m"    #include <unistd.h>

#define ANSI_COLOR_BLUE    "\x1b[34m"    #include <sys/types.h>

#define ANSI_COLOR_MAGENTA "\x1b[35m"    #include <sys/wait.h>

#define ANSI_COLOR_CYAN    "\x1b[36m"    #include <dirent.h>

#define ANSI_COLOR_RESET   "\x1b[0m"    #include <sys/stat.h>

#define MAX_ARGS 64    #include <pwd.h>

    #include <grp.h>

// Function declarations    #include <netdb.h>

char* converttostring(int num);    #include <arpa/inet.h>

    #include <termios.h>

#endif#endif

extern int fgpid;
extern int ctrlzflag;
extern char path[1024];

struct allprocesses
{
    char procid[100];
    char procname[100];    
    int flag;
};

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"
#define MAX_ARGS 64

#include "peek.h"
#include "warp.h"
#include "seek.h"
#include "queue.h"
#include "proclore.h"
#include "prompt.h"
#include "pastevents.h"
#include "extrafns.h"
#include "ioredirection_pipe.h"
#include "activities.h"
#include "ping.h"
#include "fgbg.h"
#include "iman.h"
#include "neonate.h"
#include "where.h"
#include "time_cmd.h"
#include "date_cmd.h"
#include "me_cmd.h"
#include "help_cmd.h"


#endif
