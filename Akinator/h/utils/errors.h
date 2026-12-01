#ifndef AKINATOR_ERRORS_FILE
#define AKINATOR_ERRORS_FILE
#include "../tree_declaration.h"
#include <cstdio>

const char * const AKINATOR_ERROR_MESSAGES[] = {
    "ok",
    "unexpected behavior",
    "cannot open file",
    "null ptr to node",
    "invalid user input",
};


AKINATOR_ERRORS DisplayAkinatorErrorInner(AKINATOR_ERRORS error_code, const char * file, int line, const char * func);

#define DisplayAkinatorError(error_code) \
    DisplayAkinatorErrorInner((error_code), __FILE__, __LINE__, __func__)


#endif
