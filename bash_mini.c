#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

/*
 * Parses the input line into an array of arguments.
 * Splits the input by spaces and tabs.
 * The resulting array is NULL terminated, as required by execv.
 */
void parse_input(char *line, char **args) {
    int i = 0;
    char *token = strtok(line, " \t");
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \t");
    }
    args[i] = NULL;
}

/*
 * Checks whether the given path points to an executable file.
 * Uses stat to verify file existence and execute permission.
 */
int is_executable(const char *path) {
    struct stat st;
    if (stat(path, &st) == 0 && (st.st_mode & S_IXUSR)) {
        return 1;
    }
    return 0;
}

int main() {
    char line[MAX_LINE];
    char *args[MAX_ARGS];

    /* Main shell loop */
    while (1) {
        /* Print shell prompt */
        printf("bash-mini$ ");
        fflush(stdout);

        /* Read user input */
        if (fgets(line, MAX_LINE, stdin) == NULL) {
            /* Exit on EOF */
            break;
        }

        /* Remove trailing newline character */
        line[strcspn(line, "\n")] = '\0';

        /* Parse input into arguments */
        parse_input(line, args);

        /* Ignore empty input */
        if (args[0] == NULL) {
            continue;
        }

        /* Built in command: exit */
        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        /* Built in command: cd */
        if (strcmp(args[0], "cd") == 0) {
            if (args[1] == NULL) {
                fprintf(stderr, "cd: missing argument\n");
            } else if (chdir(args[1]) != 0) {
                perror("cd");
            }
            /* cd must be executed in the parent process */
            continue;
        }

        char path[MAX_LINE];
        char *home = getenv("HOME");
        int found = 0;

        /* Search command in HOME directory */
        if (home != NULL) {
            snprintf(path, sizeof(path), "%s/%s", home, args[0]);
            if (is_executable(path)) {
                found = 1;
            }
        }

        /* Search command in /bin */
        if (!found) {
            snprintf(path, sizeof(path), "/bin/%s", args[0]);
            if (is_executable(path)) {
                found = 1;
            }
        }

        /* Search command in /usr/bin */
        if (!found) {
            snprintf(path, sizeof(path), "/usr/bin/%s", args[0]);
            if (is_executable(path)) {
                found = 1;
            }
        }

        /* Command not found in any location */
        if (!found) {
            printf("%s: Unknown Command\n", args[0]);
            continue;
        }

        /* Create child process */
        pid_t pid = fork();

        if (pid == 0) {
            /* Child process executes the command */
            execv(path, args);

            /* execv returns only if an error occurs */
            perror("exec");
            exit(1);
        } else if (pid > 0) {
            /* Parent process waits for child to finish */
            int status;
            wait(&status);

            /* Print exit status if child exited normally */
            if (WIFEXITED(status)) {
                printf("Process exited with code %d\n", WEXITSTATUS(status));
            }
        } else {
            /* fork failed */
            perror("fork");
        }
    }

    return 0;
}
