#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

// char *ascol(char *str, char *col) {
//     char *S;
//     sprintf(S, "%s%s%s", col, str, RESET);
//     return S;
// }

#define N 1024

// NOTE: temp function
void print_words() {
    // for (size_t i = 0; i < n + 1; i++) {
    //     if (words[i] == NULL) {
    //         printf("NULLLL\n");
    //         continue;
    //     }
    //     printf("w[%zu]: '%s'\n", i, words[i]);
    // }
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

// TODO: add parsing of quote as single words
size_t parse_command_words(char *raw, char **words, size_t max_len) {
    // const char *throwchars = " \\\n\t\r\0"; // TODO: check if *p2 in here
    if (*raw == '\0') {
        return 0;
    }
    size_t count = 0;
    char *p1 = raw;
    char *p2 = raw;
    bool valid_char_flag = false;
    bool dquotes_open = false;
    bool squotes_open = false;
    size_t i = 0;
    while (i++ < max_len) {
        if (*p2 == ' ' || *p2 == '\\' || *p2 == '\n' || *p2 == '\t' ||
            *p2 == '\0') {
            if (valid_char_flag) {
                words[count++] = p1;
                valid_char_flag = false;
            }
            if (*p2 == '\0') {
                break;
            }
            *p2 = '\0';
            p1 = p2 + 1;
        } else if (!valid_char_flag) {
            valid_char_flag = true;
        }
        p2++;
    }
    words[count] = NULL;
    return count;
}

void getcwd_(char *buf, size_t len) {
    char *cwd_ = getcwd(buf, len);
    strcpy(buf, cwd_);
}

char *get_showdir(char *path, char *home) {
    if (strcmp(path, home) == 0) {
        return "~";
    }
    char *delim = "/";
    char *name = strtok(path, delim);
    char *prevname;
    while (1) {
        if (name == NULL) {
            break;
        }
        prevname = name;
        name = strtok(NULL, delim);
    }
    return prevname;
}

#define RESET "\e[0m"
#define YELLOW "\e[0;33m"
#define YELLOWB "\e[1;33m"
#define YELLOWBI "\e[1;93m"
#define GREEN "\e[1;32m"
#define RED "\e[1;31m"
#define CYAN "\e[1;36m"
#define PURPLE "\e[0;35m"

int main() {

    char buffer[N];
    char *words[64];
    char *cmd;
    char cwd[256];
    char dirname[256];
    char prevwd[256];
    int status = 0;
    char *login = getlogin();
    char home[256];
    char *showdir;

    sprintf(home, "/home/%s", login);
    getcwd_(cwd, 256);

    while (1) {
        // get input
        showdir = get_showdir(cwd, home);
        char *statuscol = GREEN;
        if (status > 0) {
            statuscol = RED;
        }
        printf(
            "%s%d %s%s %s%s%s ",
            statuscol, status,
            CYAN, showdir,
            YELLOWBI, "£", RESET
        );
        get_user_input(buffer);
        size_t n = parse_command_words(buffer, words, N);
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
