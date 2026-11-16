#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
// #include <signal.h>
#include "../internal/helper.h"
// #include "../internal/log.h"

#define BUFFER_L 1024 // 2^10
#define BUFFER_M 256  // 2^8
#define BUFFER_S 64   // 2^6

// NOTE: temp function
void TEMP_print_words(char **words, size_t n) {
    for (size_t i = 0; i < n + 1; i++) {
        // if (words[i] == NULL) {
        //     printf("NULLLL\n");
        //     continue;
        // }
        printf("w[%zu]: '%s'\n", i, words[i]);
    }
}

void get_user_input(char *buffer, size_t maxlen) {
    char ch;
    bool nl_flag = false;
    size_t idx = 0;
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
        assert(idx < maxlen && "user input exceeded buffer size");
    }
    buffer[idx] = '\0';
}

void getcwd_(char *buf, size_t len) {
    char *cwd_ = getcwd(buf, len);
    strcpy(buf, cwd_);
}

#define RESET "\e[0m"
#define YELLOW "\e[0;33m"
#define YELLOWB "\e[1;33m"
#define YELLOWBI "\e[1;93m"
#define GREEN "\e[0;32m"
#define GREENB "\e[1;32m"
#define GREENU "\e[4;32m"
#define GREENI "\e[0;92m"
#define REDB "\e[1;31m"
#define CYAN "\e[1;36m"
#define BLUE "\e[0;94m"
#define PURPLE "\e[0;35m"

// TODO: figure out why only eats one C-c
void signalHandler(int sig) { printf("Interrupt handled: %d", sig); }

int main() {

    // signal(SIGINT, signalHandler);

    char buffer[BUFFER_M];
    char *words[BUFFER_S];
    char *cmd;
    char cwd[BUFFER_M];
    char prevwd[BUFFER_M];
    int status = 0;
    const char *login = getlogin();
    char home[BUFFER_M] = "/home/";
    strcat(home, login);
    char showdir[BUFFER_M];
    const char *prompt_symbol = "£";

    getcwd_(cwd, BUFFER_M);

    while (1) {

        // get input
        get_showdir(cwd, home, showdir, BUFFER_M);
        const char *statuscol = GREENI;
        if (status > 0) {
            statuscol = REDB;
        }
        printf("%s%d %s%s %s%s%s ", statuscol, status, BLUE, showdir, YELLOWBI, prompt_symbol,
               RESET);
        get_user_input(buffer, BUFFER_L);
        size_t n = split_shell_command(buffer, words, BUFFER_L);
        if (n == 0) {
            continue;
        }
        cmd = words[0];
        // print_words(words, n);

        // builtin: exit (special)
        if (strcmp(cmd, "exit") == 0 || strcmp(cmd, "qu") == 0) {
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
            getcwd_(cwd, BUFFER_M);
            continue;
        }

        // executables
        // char *env[] = {NULL};
        __pid_t pid = fork();
        if (pid == 0) {
            execvp(cmd, words);
            // perror("execvp"); // execvp: No such file or directory
            // fprintf(stderr, "errno: %d\n", errno); // NOTE: errno always 2
            fprintf(stderr, "toysh: command not found: %s\n", cmd);
            exit(EXIT_FAILURE);
        }
        waitpid(pid, &status, 0);
    }
    puts("bye <3");
    return 0;
}
