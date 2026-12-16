#ifndef DISPLAY_H
#define DISPLAY_H

#define MAX_MSG_LEN 256
#define WELCOME_PROMPT "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define FIRST_PROMPT "enseash % "
#define EXIT_MESSAGE "Bye bye...\n"

void display_welcome_prompt(void);
void display_first_prompt(void);
void display_exit_message(void);

#endif

