#include <stdlib.h>
#include <string.h>
#include "display.h"
#include "shell.h"


int main(void) {
    char command[MAX_CMD_LEN];
    int status = 0;
    long exec_time_ms = 0;
    int has_executed = 0;

    display_welcome_prompt();

    while (1) {
		/* Avoid showing a fake [exit:0] status before any command has actually run */
        if (has_executed) {
            display_status_prompt(status, exec_time_ms);
        } else {
            display_first_prompt();
        }
        ssize_t bytes_read = read_command(command, MAX_CMD_LEN);
        if (bytes_read <= 0) {
            break;
        }
		if (strncmp(command, EXIT_CMD, MAX_CMD_LEN) == 0) {
            break;
        }

        if (execute_command(command, &status, &exec_time_ms)) {
			has_executed=1;
		}
    }

    display_exit_message();
    return EXIT_SUCCESS;
}
