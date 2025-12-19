#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

void parse_input(char *line, char **args) {
    int i = 0;
    char *token = strtok(line, " \t");
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \t");
    }
    args[i] = NULL;
}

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

    while (1) {
        printf("bash-mini$ ");
        fflush(stdout);

        if (fgets(line, MAX_LINE, stdin) == NULL) {
            break;
        }

        line[strcspn(line, "\n")] = '\0';

        parse_input(line, args);

        if (args[0] == NULL) {
            continue;
        }

        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        if (strcmp(args[0], "cd") == 0) {
            if (args[1] == NULL) {
                fprintf(stderr, "cd: missing argument\n");
            } else if (chdir(args[1]) != 0) {
                perror("cd");
            }
            continue;
        }

        char path[MAX_LINE];
        char *home = getenv("HOME");
        int found = 0;

        if (home != NULL) {
            snprintf(path, sizeof(path), "%s/%s", home, args[0]);
            if (is_executable(path)) {
                found = 1;
            }
        }

        if (!found) {
            snprintf(path, sizeof(path), "/bin/%s", args[0]);
            if (is_executable(path)) {
                found = 1;
            }
        }

        if (!found) {
            snprintf(path, sizeof(path), "/usr/bin/%s", args[0]);
            if (is_executable(path)) {
                found = 1;
            }
        }

        if (!found) {
            printf("%s: Unknown Command\n", args[0]);
            continue;
        }

        pid_t pid = fork();

        if (pid == 0) {
            execv(path, args);
            perror("exec");
            exit(1);
        } else if (pid > 0) {
            int status;
            wait(&status);
            if (WIFEXITED(status)) {
                printf("Process exited with code %d\n", WEXITSTATUS(status));
            }
        } else {
            perror("fork");
        }
    }

    return 0;
}
