#ifndef __MAIN_H__
#   define __MAIN_H__

typedef int (*prt_fn)(char const *, ...);

#   define DEBUGLINE                           \
do {                                           \
    prt_fn f = printf;                         \
    f("%s %d\n", __FILE__, __LINE__);          \
} while(0)

#   define DEBUG(fmt, ...)                                  \
do {                                                        \
    prt_fn f = printf;                                      \
    f("%s %d:" fmt "\n", __FILE__, __LINE__, __VA_ARGS__);  \
} while(0)


#define ERROR(msg)                                  \
do {                                                \
    extern int fprintf(FILE*, char const*, ...);    \
    fprintf(stderr, "%s:%d:", __FILE__, __LINE__);  \
    extern void perror(char const*);                \
    perror(msg);                                    \
} while (0)

#define NULLABLE
#define NONNULL

// typedef signed char s8_t;

#endif
