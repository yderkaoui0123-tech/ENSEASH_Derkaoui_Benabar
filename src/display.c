#include <unistd.h>
#include <string.h>
#include "display.h"

void display_welcome_prompt(void) {
    write(STDOUT_FILENO, WELCOME_PROMPT, strnlen(WELCOME_PROMPT, MAX_MSG_LEN));
}

void display_first_prompt(void) {
    write(STDOUT_FILENO, FIRST_PROMPT, strnlen(FIRST_PROMPT, MAX_MSG_LEN));
}

void display_exit_message(void) {
    write(STDOUT_FILENO, EXIT_MESSAGE, strnlen(EXIT_MESSAGE, MAX_MSG_LEN));
}
