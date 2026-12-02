#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include "../internal/helper.h"
#include "../internal/ansi.h"
#include "../internal/log.h"
#include <readline/readline.h>
#include <readline/history.h>

// rl_read_key();

#define BUFFER_L 4096 // 2^12
#define BUFFER_M 256  // 2^8
#define BUFFER_S 64   // 2^6

// NOTE: temp function
void TEMP_print_words(char **words, size_t n) {
    for (size_t i = 0; i < n + 1; i++) {
        if (words[i] == NULL) {
            break;
        }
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
        } else if (ch == '\\') {
            nl_flag = true;
        } else if (ch == EOF) {
            puts(""); // else leaves % in stdin
            exit(0);
            break;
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

// TODO: figure out why only eats one C-c
void signalHandler(int sig) { printf("Interrupt handled: %d", sig); }

int main() {

    // char *ret = readline("some me something > ");
    // DEBUGS(ret);
    // return 0;

    // signal(SIGINT, signalHandler);

    const char *HOME = getenv("HOME");

    // char buffer[BUFFER_L];
    char *buffer;
    char *words[BUFFER_S];
    char *cmd;
    char cwd[BUFFER_M];
    char prevwd[BUFFER_M];
    int status = 0;
    char showdir[BUFFER_S];
    const char *prompt_symbol = "£";

    getcwd_(cwd, BUFFER_M);

    buffer = malloc(sizeof(char));

    while (1) {


        // get input
        get_showdir(cwd, HOME, showdir, BUFFER_S);
        const char *statuscol = GREENI;
        if (status > 0) {
            statuscol = REDB;
        }
        char *S;
        sprintf(S, "%s%d %s%s %s%s%s ", statuscol, status, BLUE, showdir, YELLOWBI, prompt_symbol,
               RESET);
        // memset(buffer, 0, BUFFER_L);
        // get_user_input(buffer, BUFFER_L);
        free(buffer);
        buffer = readline(S);
        if (strlen(buffer) > 0) {
            add_history(buffer);
        }
        if (split_shell_command(buffer, words, BUFFER_L) == 0) {
            continue;
        }
        // TEMP_print_words(words, BUFFER_S);

        // Save into command history
        // ...

        if (words[0][0] == '#') {
            continue;
        }

        // preprocess command
        // expand_subcommands(words, BUFFER_S);
        expand_envvars(buffer, BUFFER_L, words, BUFFER_S);
        // expand_braces(words, BUFFER_S); // NOTE: rethink

        cmd = words[0];

        // builtin: exit (special)
        if (strcmp(cmd, "exit") == 0 || strcmp(cmd, "qu") == 0) {
            break;
        }

        // builtin: cd
        if (strcmp(cmd, "cd") == 0) {
            char *dst = words[1];
            if (dst == NULL) {
                chdir(HOME);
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
