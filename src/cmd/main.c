#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
// #include <signal.h>
#include "../internal/helper.h"

// char *ascol(char *str, char *col) {
//     char *S;
//     sprintf(S, "%s%s%s", col, str, RESET);
//     return S;
// }

#define N 1024

// NOTE: temp function
void print_words(char **words, size_t n) {
    for (size_t i = 0; i < n + 1; i++) {
        // if (words[i] == NULL) {
        //     printf("NULLLL\n");
        //     continue;
        // }
        printf("w[%zu]: '%s'\n", i, words[i]);
    }
}

void get_user_input(char *buffer) {
    char ch;
    bool nl_flag = false;
    int idx = 0;
    while (1) {
        ch = getchar();
        if (ch == '\n') {
            if (nl_flag) {
                nl_flag = false;
            } else {
                break;
            }
        }
        if (ch == '\\') {
            nl_flag = true;
        }
        buffer[idx++] = ch;
        assert(idx < N && "user input exceeded buffer size");
    }
    buffer[idx] = '\0';
}

void getcwd_(char *buf, size_t len) {
    char *cwd_ = getcwd(buf, len);
    strcpy(buf, cwd_);
}

void get_showdir(char *path, char *home, char *showdir) {
    if (strcmp(path, home) == 0) {
        strcpy(showdir, "~");
    }
    const char *delim = "/";
    char *name = strtok(path, delim);
    char *prevname;
    while (1) {
        if (name == NULL) {
            break;
        }
        prevname = name;
        name = strtok(NULL, delim);
    }
    strcpy(showdir, prevname);
}

#define RESET "\e[0m"
#define YELLOW "\e[0;33m"
#define YELLOWB "\e[1;33m"
#define YELLOWBI "\e[1;93m"
#define GREEN "\e[1;32m"
#define RED "\e[1;31m"
#define CYAN "\e[1;36m"
#define BLUE "\e[0;94m"
#define PURPLE "\e[0;35m"

// TODO: figure out why only eats one C-c
void signalHandler(int sig) {
    printf("Interrupt handled: %d", sig);
}

int main() {

    // signal(SIGINT, signalHandler);

    char buffer[N];
    char *words[64];
    char *cmd;
    char cwd[256];
    char dirname[256];
    char prevwd[256];
    int status = 0;
    const char *login = getlogin();
    char home[256];
    sprintf(home, "/home/%s", login);
    char showdir[128];
    const char *prompt_icon = "£";

    getcwd_(cwd, 256);

    while (1) {

        // get input
        get_showdir(cwd, home, showdir);
        const char *statuscol = GREEN;
        if (status > 0) {
            statuscol = RED;
        }
        printf(
            "%s%d %s%s %s%s%s ",
            statuscol, status,
            BLUE, showdir,
            // BLUE, "~/[1]/toyshell",
            YELLOWBI, prompt_icon, RESET
        );
        get_user_input(buffer);
        size_t n = split_shell_command(buffer, words, N);
        cmd = words[0];
        // print_words(words, n);

        // builtin: exit (special)
        if (strcmp(cmd, "exit") == 0) {
            break;
        }

        // builtin: cd
        if (strcmp(cmd, "cd") == 0) {
            char *dst = words[1];
            if (dst == NULL) {
                chdir(home);
            } else if (strcmp(dst, "-") == 0) {
                chdir(prevwd);
            } else {
                chdir(dst);
            }
            strcpy(prevwd, cwd);
            getcwd_(cwd, 256);
            continue;
        }

        // executables
        char *env[] = {NULL};
        __pid_t pid = fork();
        if (pid == 0) {
            execvp(cmd, words);
            perror("execvp");
            fprintf(stderr, "errno: %d\n", errno);
            exit(EXIT_FAILURE);
        }
        waitpid(pid, &status, 0);
    }
    printf("\nbye <3\n");

    return 0;
}
