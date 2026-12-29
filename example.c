#include "error_list.h"

int main(void)
{
    ErrorList errs;
    ErrorList_init(&errs);

    ErrorList_add(&errs, 3, 14, "expected ';' after expression");
    ErrorList_add(&errs, 7, 3, "undeclared identifier '%s'", "count");

    int failed = ErrorList_has_errors(&errs);

    ErrorList_print(&errs, "source.c", stderr);

    ErrorList_deinit(&errs);

    return failed;
}
