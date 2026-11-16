#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// TODO: add parsing of quote as single words
size_t split_shell_command(char raw[], char *words[], size_t max_len) {
    const char *throwchars = " \\\n\t\r\0";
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
        if (strchr(throwchars, *p2)) {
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
