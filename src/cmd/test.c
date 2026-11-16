#include "../../lib/utest.h"
#include "../internal/helper.h"
#include <string.h>

#define N 1024

void TEST_SPLIT(int *utest_result, const char *string, const char **expected) {
    char buffer[N];
    strcpy(buffer, string);
    char *words[64];
    size_t n = split_shell_command(buffer, words, N);
    for (size_t i = 0; i < n + 1; i++) {
        if (expected[i] == NULL) {
            ASSERT_TRUE(words[i] == NULL);
            continue;
        }
        if (strcmp(expected[i], words[i]) != 0) {
            char msg[256];
            sprintf(msg, "%s != %s", expected[i], words[i]);
            ASSERT_TRUE_MSG(0, msg);
        }
    }
}

// TEST:
UTEST(split, basic) {
    const char *string = "word1 word2";
    const char *expected[] = {"word1", "word2", NULL};
    TEST_SPLIT(utest_result, string, expected);
}

// TEST:
UTEST(split, padding) {
    const char *string = "  word1 \t   \\ \n word2  \n";
    const char *expected[] = {"word1", "word2", NULL};
    TEST_SPLIT(utest_result, string, expected);
}

// TEST:
UTEST(split, remove_quotes_double) {
    const char *string = "word1 \"word2\"";
    const char *expected[] = {"word1", "word2", NULL};
    TEST_SPLIT(utest_result, string, expected);
}

// TEST:
UTEST(split, remove_quotes_single) {
    const char *string = "word1 'word2'";
    const char *expected[] = {"word1", "word2", NULL};
    TEST_SPLIT(utest_result, string, expected);
}

// TEST:
UTEST(split, group_quotes_double) {
    const char *string = "word1 \"more words\" \"even more words\"";
    const char *expected[] = {"word1", "more words", "even more words", NULL};
    TEST_SPLIT(utest_result, string, expected);
}

// TEST:
UTEST(split, group_quotes_single) {
    const char *string = "word1 'more words' 'even more words'";
    const char *expected[] = {"word1", "more words", "even more words", NULL};
    TEST_SPLIT(utest_result, string, expected);
}

// TEST:
UTEST(split, quotes_within_double) {
    const char *string = "python3 -c \"print('Hello there')\"";
    const char *expected[] = {"python3", "-c", "print('Hello there')", NULL};
    TEST_SPLIT(utest_result, string, expected);
}

// TEST:
UTEST(split, quotes_within_single) {
    const char *string = "python3 -c 'print(\"Hello there\")'";
    const char *expected[] = {"python3", "-c", "print(\"Hello there\")", NULL};
    TEST_SPLIT(utest_result, string, expected);
}

// TODO: consider stuff like this:
// ARGS="--filter='this' --more" make run

UTEST_MAIN();
