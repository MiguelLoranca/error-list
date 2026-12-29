#ifndef ERROR_LIST_H
#define ERROR_LIST_H

#include <stddef.h>
#include <stdio.h>

typedef struct {
    char *msg; /* owned by the list */
    int line;
    int col;
} Error;

typedef struct {
    Error *items;
    size_t len;
    size_t cap;
    size_t dropped; /* errors lost because memory ran out */
} ErrorList;

#if defined(__GNUC__)
#define PRINTF_LIKE(fmt, args) __attribute__((format(printf, fmt, args)))
#else
#define PRINTF_LIKE(fmt, args)
#endif

void ErrorList_init(ErrorList *list);
void ErrorList_deinit(ErrorList *list);
void ErrorList_add(ErrorList *list, int line, int col, const char *fmt, ...)
    PRINTF_LIKE(4, 5);
int ErrorList_has_errors(const ErrorList *list);
void ErrorList_print(const ErrorList *list, const char *filename, FILE *out);

#endif
