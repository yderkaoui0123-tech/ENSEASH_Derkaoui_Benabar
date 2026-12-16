#ifndef SHELL_H
#define SHELL_H

#include <stddef.h>
#include <sys/types.h>

#define MAX_CMD_LEN 128

ssize_t read_command(char *buffer, size_t max_len);
void execute_command(const char *command);

#endif
