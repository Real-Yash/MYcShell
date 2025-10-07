#include "headers.h"
#include "where.h"

// Function to implement 'where' command (similar to pwd)
void where(char* str) {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s\n", cwd);
    } else {
        perror("getcwd() error");
    }
}