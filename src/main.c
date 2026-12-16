#include <stdlib.h>
#include <string.h>
#include "display.h"
#include "shell.h"

/* Entry point: displays the welcome message and runs the REPL loop */
int main(void) {
    char command[MAX_CMD_LEN];

    display_welcome_prompt();

    while (1) {
        display_first_prompt();

        ssize_t bytes_read = read_command(command, MAX_CMD_LEN);
        if (bytes_read <= 0) {
            break;
        }
		if (strncmp(command, EXIT_CMD, MAX_CMD_LEN) == 0) {
            break;
        }

        execute_command(command);
    }

    display_exit_message();
    return EXIT_SUCCESS;
}
