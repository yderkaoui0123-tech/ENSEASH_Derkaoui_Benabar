#ifndef SHELL_H
#define SHELL_H

#include <stddef.h>
#include <sys/types.h>

#define MAX_CMD_LEN 128
#define EXIT_CMD "exit"
#define MS_PER_SEC 1000L
#define NS_PER_MS 1000000L

ssize_t read_command(char *buffer, size_t max_len);
int execute_command(const char *command, int *status, long *exec_time_ms);

#endif
