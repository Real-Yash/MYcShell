#include "headers.h"#include "headers.h"

#include "me_cmd.h"#include "me_cmd.h"



// Function to implement 'me' command (display username)// Function to implement 'me' command - prints username

void me_cmd(char* str) {void me_cmd(char* str) {

#ifdef _WIN32    char *username = getenv("USERNAME");

    char username[256];    if (username == NULL) {

    DWORD username_len = sizeof(username);        username = getenv("USER"); 

    if (GetUserName(username, &username_len)) {    }

        printf("Current user: %s\n", username);    if (username == NULL) {

    } else {        username = "Unknown";

        perror("GetUserName failed");    }

    }    

#else    printf("Current user: %s\n", username);

    // Unix implementation}
    char username[256];
    struct passwd *pw = getpwuid(getuid());
    if (pw) {
        printf("Current user: %s\n", pw->pw_name);
    } else {
        perror("getpwuid");
    }
#endif
}