#include "headers.h"
#include "ioredirection_pipe.h"

// Handle input/output redirection
int io_redirect(char* command) {
    int inputfd = STDIN_FILENO;
    int outputfd = STDOUT_FILENO;
    int ret_fd = -1;
    
    char* input_file = NULL;
    char* output_file = NULL;
    int append_mode = 0;
    
    // Parse command for redirection
    char* cmd_copy = strdup(command);
    char* token = strtok(cmd_copy, " \t");
    int in_found = 0;
    int out_found = 0;
    
    while(token != NULL) {
        if(strcmp(token, "<") == 0) {
            in_found = 1;
        } else if(strcmp(token, ">") == 0) {
            out_found = 1;
        } else if(strcmp(token, ">>") == 0) {
            out_found = 1;
            append_mode = 1;
        } else if(in_found) {
            input_file = strdup(token);
            in_found = 0;
        } else if(out_found) {
            output_file = strdup(token);
            out_found = 0;
        }
        token = strtok(NULL, " \t");
    }
    
    // Handle input redirection
    if(input_file) {
        inputfd = open(input_file, O_RDONLY);
        if(inputfd < 0) {
            perror("Error opening input file");
            free(cmd_copy);
            return -1;
        }
        dup2(inputfd, STDIN_FILENO);
        close(inputfd);
        free(input_file);
    }
    
    // Handle output redirection
    if(output_file) {
        if(append_mode) {
            outputfd = open(output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
        } else {
            outputfd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        }
        
        if(outputfd < 0) {
            perror("Error opening output file");
            free(cmd_copy);
            return -1;
        }
        
        ret_fd = dup(STDOUT_FILENO); // Save original stdout for later restoration
        dup2(outputfd, STDOUT_FILENO);
        close(outputfd);
        free(output_file);
    }
    
    free(cmd_copy);
    return ret_fd;
}

// Handle pipe redirection
void io_pipe_handling(char** commands, int pipe_count, void* procarr, int* numprocess, void* procarract, int* numprocessact, char* prevdir, char* homedir) {
    if(pipe_count <= 0) return;
    
    int in_fd = STDIN_FILENO;
    int status;
    
    // For each command in the pipe chain
    for(int i = 0; i < pipe_count; i++) {
        int pipefd[2];
        
        // Create pipe for all but the last command
        if(i < pipe_count - 1) {
            if(pipe(pipefd) < 0) {
                perror("Error creating pipe");
                return;
            }
        }
        
        // Fork for each command
        pid_t pid = fork();
        
        if(pid < 0) {
            perror("Fork failed");
            return;
        } else if(pid == 0) {
            // Child process
            
            // Set input to the read end of the previous pipe
            if(in_fd != STDIN_FILENO) {
                dup2(in_fd, STDIN_FILENO);
                close(in_fd);
            }
            
            // Set output to the write end of the current pipe
            if(i < pipe_count - 1) {
                close(pipefd[0]);
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[1]);
            }
            
            // Execute the command
            char* args[64];
            int arg_count = 0;
            
            char* token = strtok(commands[i], " \t");
            while(token != NULL && arg_count < 63) {
                args[arg_count++] = token;
                token = strtok(NULL, " \t");
            }
            args[arg_count] = NULL;
            
            if(execvp(args[0], args) < 0) {
                perror("Command execution failed");
                exit(EXIT_FAILURE);
            }
            
            exit(EXIT_SUCCESS);
        } else {
            // Parent process
            
            // Close the read end of the previous pipe
            if(in_fd != STDIN_FILENO) {
                close(in_fd);
            }
            
            // Set the read end of the current pipe as the input for the next command
            if(i < pipe_count - 1) {
                close(pipefd[1]);
                in_fd = pipefd[0];
            }
            
            // Wait for the last command in the pipeline
            if(i == pipe_count - 1) {
                waitpid(pid, &status, 0);
            }
        }
    }
}