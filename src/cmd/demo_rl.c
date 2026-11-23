#include <stdio.h>
#include <stdlib.h>

#include <readline/history.h>
#include <readline/readline.h>

int main(int argc, char **argv) {

    if (argc > 1 && strcmp(argv[1], "-d") == 0) {
        rl_bind_key('\t', rl_insert);
    }

    char *buf;
    while ((buf = readline("£ ")) != NULL) {
        if (strlen(buf) > 0) {
            add_history(buf);
        }

        printf("[%s]\n", buf);

        // readline malloc's a new buffer every time.
        free(buf);
    }

    return 0;
}
