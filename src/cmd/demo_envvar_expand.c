#include "../internal/ansi.h"
#include "../internal/helper.h"
#include "../internal/log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void print_buffer(const char *buffer, size_t len) {
    char ch;
    size_t wid = 16;
    const char *NULL_COL = YELLOW; // YELLOW or RESET
    const char *CHAR_COL = CYAN;   // RESET or CYAN
    printf("\n  BUFFER:\n\n");
    for (size_t j = 0; j < len / wid; j++) {
        if (j < 10)
            printf("  %zu: |", j);
        else
            printf(" %zu: |", j);
        for (size_t i = 0; i < wid; i++) {
            ch = buffer[j * wid + i];
            if (ch == '\0') {
                printf("%s0%s", NULL_COL, RESET);
            } else if (ch == '\n') {
                printf("%sn%s", REDB, RESET);
            } else if (ch == '\r') {
                printf("%sr%s", REDB, RESET);
            } else if (ch == '\t') {
                printf("%st%s", REDB, RESET);
            } else if ((int)ch < 32) {
                printf("%s_%s", RESET, RESET);
            } else if ((int)ch == 127) {
                printf("%sD%s", REDB, RESET);
            } else {
                printf("%s%c%s", CHAR_COL, ch, RESET);
            }
        }
        printf("|\n");
    }
    puts("");
}

int main() {

    size_t BUFF_N = 256;
    size_t WORD_N = 16;

    char buffer[BUFF_N];
    char *words[WORD_N];
    memset(buffer, 0, BUFF_N);
    char *msg = "echo\0love-him-$USER-$PWD-xxx\0>\0file.txt\0${HOME}\0"; // len 21
    memcpy(buffer, msg, 48);

    words[0] = &buffer[0];
    words[1] = &buffer[5];
    words[2] = &buffer[29];
    words[3] = &buffer[31];
    words[4] = &buffer[40];
    words[5] = NULL;

    // msg = "new word blah blah";
    // strcpy(&buffer[30], msg);
    // char **word;
    // word = &words[3];
    // *word = &buffer[30];

    // DEBUGS(words[0]);
    // DEBUGS(words[1]);
    // DEBUGS(words[2]);
    // DEBUGS(words[3]);

    expand_envvars(buffer, BUFF_N, words, WORD_N);

    DEBUG("WORDS");
    char **word = &words[0];
    while (*word != NULL) {
        DEBUGS(*word++);
    }

    // print buffer
    print_buffer(buffer, BUFF_N);

    return 0;
}
