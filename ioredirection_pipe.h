#ifndef IOREDIRECTION_PIPE_H_
#define IOREDIRECTION_PIPE_H_

int io_redirect(char* command);
void io_pipe_handling(char** commands, int pipe_count, void* procarr, int* numprocess, void* procarract, int* numprocessact, char* prevdir, char* homedir);

#endif