#include "log.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define $ '$'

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

/*
        if (!reading_name) {
            if (*ptr == '$') {
                reading_name = true;
            }
        } else {
            if (!braces_open && *ptr == '{') {
                braces_open = true;
            } else if (braces_open && *ptr == '}') {
                braces_open = false;
                reading_name = false;
            }
        }
*/

// is_valid_varname_char returns true if char is alpha numeric or _.
// TODO: implement fully
bool is_valid_varname_char(char ch) {
    int n = ch;
    if (n >= 65 && n <= 90) {
        return true;
    }
    return false;
}

// expand_envvars_in_word assumes word contains envvar name, will start copying chars to newword
int expand_envvars_in_word(const char *word, char *new_word, size_t maxlen) {
    const char *ptr = word;
    bool braces_open = false;
    bool reading_name = false;
    char *nwptr = new_word;
    char name[64];
    size_t name_i = 0;
    while (1) {
        if (!reading_name) {
            if (*ptr == $) {
                reading_name = true;
            } else {
                *nwptr++ = *ptr;
            }
        } else {
            bool done_reading = false;
            if (*ptr == '{') {
                braces_open = true;
            } else if (is_valid_varname_char(*ptr)) {
                name[name_i++] = *ptr;
            } else if (*ptr == '}') {
                ptr++;
                done_reading = true;
            } else {
                done_reading = true;
            }

            if (done_reading) {
                reading_name = false;
                name[name_i] = '\0';
                name_i = 0;
                // DEBUGS(name);
                const char *ENV = getenv(name);
                // DEBUGS(ENV);
                if (ENV != NULL) {
                    size_t len = strlen(ENV) + 1;
                    memcpy(nwptr, ENV, len);
                    nwptr += len - 1;
                }
                *nwptr++ = *ptr;
            }
        }
        if (*ptr++ == '\0') {
            break;
        }
    }
    *nwptr = '\0';
    // DEBUG("new_word: %s", new_word);
    return 0;
}

bool word_contains_$(const char *word) {
    if (word == NULL) {
        return false;
    }
    while (*word != '\0') {
        if (*word++ == $) {
            return true;
        }
    }
    return false;
}

char *find_empty_region_start(const char *buffer, size_t len) {
    const char *ptr = &buffer[len];
    while (*--ptr == '\0')
        ;
    ptr++;
    ptr++;
    return (char *)ptr;
}

// expand_envvars will look for $NAME or ${NAME} patterns in the words, then create a new word in
// buffer space with the inserted ENVVAR
void expand_envvars(char *buffer, const size_t bufferlen, char **words, const size_t wordslen) {
    size_t i = 0;
    char **word;
    size_t BUFFSIZE = 2048;
    char word_buff[BUFFSIZE];
    char *write_zone;
    while (i < wordslen) {
        write_zone = find_empty_region_start(buffer, bufferlen);
        word = &words[i++];
        // DEBUGS(*word);
        if (*word == NULL) {
            break;
        }
        if (word_contains_$(*word)) {
            expand_envvars_in_word(*word, word_buff, BUFFSIZE);
            strcpy(write_zone, word_buff);
            *word = write_zone;
        }
    }
}
