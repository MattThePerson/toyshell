#ifndef TSH_HELPER_H
#define TSH_HELPER_H

#include <stdio.h>

size_t split_shell_command(char *raw, char **words, size_t max_len);
void get_showdir(const char *path, const char *home, char *showdir, size_t maxlen);

#endif // TSH_HELPER_H
