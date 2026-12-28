#ifndef RC1_TESTS_CHECK_H
#define RC1_TESTS_CHECK_H

#include <stdio.h>
#include <stdlib.h>

/* Ends the test program with an error when the condition is false. */
#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            (void)fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
            exit(EXIT_FAILURE);                                                 \
        }                                                                       \
    } while (0)

#define RUN(test)                    \
    do {                             \
        test();                      \
        (void)printf("passed: %s\n", #test); \
    } while (0)

#endif
