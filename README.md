# Compte rendu — TP ENSEASH

## Présentation

`enseash` est un micro-shell en C qui permet d'exécuter des commandes simples en s'appuyant uniquement sur les appels système POSIX (`read`, `write`, `fork`, `execlp`, `wait`, `clock_gettime`), sans passer par `printf`. Le projet est découpé en trois modules :

* `include/display.h` et `src/display.c` : constantes d'affichage, formatage et écriture des prompts sur `STDOUT`.
* `include/shell.h` et `src/shell.c` : lecture sur `STDIN`, création des processus, exécution des commandes et mesure du temps.
* `src/main.c` : boucle principale (REPL) et gestion de la sortie du shell.

Le dépôt s'arrête à la **question 5**.

---

## Compilation et exécution

```bash
gcc -Wall -Wextra -Iinclude src/*.c -o enseash
./enseash
```

---

## Avancement, code réalisé et répartition du travail

### Question 1 — Message d'accueil et premier prompt *(fait par l'enseignant)*
Base fournie au départ : affichage du message de bienvenue et du prompt `enseash % ` avec `write`.

### Question 2 — Boucle principale et exécution de commandes simples *(initié par l'enseignant, terminé avec l'IA)*
La boucle lit l'entrée utilisateur avec `read`, supprime le `\n` final, puis crée un processus fils via `fork()`. Le fils remplace son image par la commande demandée grâce à `execlp`, tandis que le père attend sa fin avec `wait` pour éviter les processus zombies. L'organisation modulaire (`src/` et `include/`) a été finalisée avec l'aide de l'IA.

### Question 3 — Sortie du shell avec `exit` et `Ctrl+D` *(fait par moi)*
La sortie est gérée directement dans le processus père (car un `exit` lancé dans un fils ne fermerait pas le shell). J'ai testé la saisie avec `strncmp(command, EXIT_CMD, MAX_CMD_LEN) == 0` pour éviter de valider des préfixes comme `exit123`, et géré `Ctrl+D` (`bytes_read == 0`) avec un retour à la ligne avant d'afficher `Bye bye...`.

### Question 4 — Code de retour et signal dans le prompt *(fait par moi, corrigé avec l'IA)*
J'ai remplacé `wait(NULL)` par `wait(status)` et ajouté la fonction `display_status_prompt` pour décoder le champ `status` avec les macros `WIFEXITED`/`WEXITSTATUS` (`[exit:x]`) et `WIFSIGNALED`/`WTERMSIG` (`[sign:x]`), le tout formaté via `snprintf` puis écrit avec `write`. Un drapeau `has_executed` empêche d'afficher un faux `[exit:0]` avant qu'une première commande ait été lancée.

* **Corrections apportées avec l'IA :** ajout des `#include <stdio.h>` et `<sys/wait.h>` manquants dans `src/display.c`, correction du prototype de `execute_command` dans `include/shell.h` (passé de `void` à `int` avec le paramètre `int *status`), et remplacement du dernier `wait(NULL)` resté dans `src/shell.c`.
* **Tests :** `ls`, `true`, `false` et `date` basculent bien entre `[exit:0]` et `[exit:1]`, et les commandes inexistantes retournent `[exit:1]`. Pendant le test de `sl`, appuyer sur une touche durant l'animation laissait un caractère parasite dans le tampon d'entrée, provoquant immédiatement une erreur `: No such file or directory` et un retour à `[exit:1]`. Le test de signal se fait avec `cat` lancé dans `enseash` et tué via `pkill -9 cat` depuis un second terminal.

### Question 5 — Temps d'exécution en millisecondes *(fait par moi, assisté par l'IA)*
La durée d'exécution est mesurée dans le père avec `clock_gettime(CLOCK_MONOTONIC, ...)` juste avant `fork()` et juste après `wait(status)`. La différence entre les deux `struct timespec` est convertie en millisecondes et passée par pointeur à `main`, puis affichée au format `enseash [exit:0|12ms] % ` (ou `[sign:x|...ms]`).

