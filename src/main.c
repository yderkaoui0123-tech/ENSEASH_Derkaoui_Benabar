#include <stdlib.h>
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

        execute_command(command);
    }

    return EXIT_SUCCESS;
}
