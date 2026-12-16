#include <unistd.h>
#include <string.h>
#include "display.h"
#include <stdio.h>
#include <sys/wait.h>

void display_welcome_prompt(void) {
    write(STDOUT_FILENO, WELCOME_PROMPT, strnlen(WELCOME_PROMPT, MAX_MSG_LEN));
}

void display_first_prompt(void) {
    write(STDOUT_FILENO, FIRST_PROMPT, strnlen(FIRST_PROMPT, MAX_MSG_LEN));
}

void display_exit_message(void) {
    write(STDOUT_FILENO, EXIT_MESSAGE, strnlen(EXIT_MESSAGE, MAX_MSG_LEN));
}

void display_status_prompt(int status, long exec_time_ms) {
    char prompt[MAX_MSG_LEN];
	/* Decode raw wait() bitfield and format into a bounded buffer to avoid printf */
    if (WIFEXITED(status)) {
        snprintf(prompt, MAX_MSG_LEN, EXIT_PROMPT_FMT, WEXITSTATUS(status),exec_time_ms);
        write(STDOUT_FILENO, prompt, strnlen(prompt, MAX_MSG_LEN));
    } else if (WIFSIGNALED(status)) {
        snprintf(prompt, MAX_MSG_LEN, SIGN_PROMPT_FMT, WTERMSIG(status), exec_time_ms);
        write(STDOUT_FILENO, prompt, strnlen(prompt, MAX_MSG_LEN));
    } else {
        display_first_prompt();
    }
}
