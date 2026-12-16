#ifndef SHELL_H
#define SHELL_H

#include <stddef.h>
#include <sys/types.h>

#define MAX_CMD_LEN 128
#define EXIT_CMD "exit"

ssize_t read_command(char *buffer, size_t max_len);
int execute_command(const char *command, int *status);

#endif
