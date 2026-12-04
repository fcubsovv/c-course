#ifndef DIFFERENTIATOR_DECLARATION
#define DIFFERENTIATOR_DECLARATION
#include <stdint.h>

enum NODE_TYPE {
    OP                  =  2,
    VAR                 =  1,
    NUM                 =  0,
    UN  EXPECTED_RES      = -1,
};

enum OPERATION_TYPES {
    UNKNOWN             = -1,
    ADD                 =  1,
    SUB                 =  2,
    MUL                 =  3,
    DIV                 =  4,
    POW                 =  5,//TODO
};

enum DIFFERENTIATOR_ERRORS {
    diff_allright           =  0,
    diff_null_ptr_to_node   = -1,
    diff_cannot_open_file   = -2,
    diff_null_ptr_to_line   = -3,
    diff_syntax_error       = -4,

};

struct node_t {
    NODE_TYPE node_type;
    double   node_val;
    node_t * left;
    node_t * right;
};

#endif
