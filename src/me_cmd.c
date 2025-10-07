#include "headers.h"
#include "me_cmd.h"

// Function to implement 'me' command (display username)
void me_cmd(char* str) {
#ifdef _WIN32
    char username[256];
    DWORD username_len = sizeof(username);
    if (GetUserName(username, &username_len)) {
        printf("Current user: %s\n", username);
    } else {
        perror("GetUserName failed");
    }
#else
    // Unix implementation
    char username[256];
    struct passwd *pw = getpwuid(getuid());
    if (pw) {
        printf("Current user: %s\n", pw->pw_name);
    } else {
        perror("getpwuid");
    }
#endif
}