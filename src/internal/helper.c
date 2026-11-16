#include <assert.h>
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
    // bool dquotes_open = false;
    // bool squotes_open = false;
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

// get_showdir returns strcpy return value
void get_showdir(const char *path, const char *home, char *showdir, size_t maxlen) {
    bool tilde_home = true;
    char pref[4] = "/";
    char pathfmt[maxlen];
    char *pathptr = pathfmt;
    strcpy(pathfmt, path);
    // path to non-const
    bool under_home = (strncmp(home, path, strlen(home)) == 0);
    if (tilde_home && under_home) {
        strcpy(pref, "~/");
        pathptr = &pathfmt[strlen(home)];
    }
    // get dirnams
    const char *sep = "/";
    char *dirs[16];
    size_t dir_count = 0;
    char *p = strtok(pathptr, sep);
    while (p != NULL) {
        dirs[dir_count++] = p;
        p = strtok(NULL, sep);
    }

    // format showdir
    const char *dirname = dirs[dir_count - 1];
    int n;
    if (dir_count == 0) {
        n = snprintf(showdir, maxlen, "%s", pref);
    } else if (dir_count == 1) {
        n = snprintf(showdir, maxlen, "%s%s/", pref, dirname);
    } else {
        n = snprintf(showdir, maxlen, "%s[%zu]/%s/", pref, dir_count - 1, dirname);
    }
    assert(n >= 0 && n < (int)maxlen && "formatting overflowed or failed");
    if (strlen(showdir) > 1) {
        showdir[strlen(showdir) - 1] = '\0';
    }
}
