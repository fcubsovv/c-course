#ifndef DIFFERENTIATOR_DECLARATION
#define DIFFERENTIATOR_DECLARATION
#include <stdint.h>


enum NODE_TYPE {
    operation_mul       =  1,
    operation_power     =  5,
    operation_sub       =  4,
    operation_add       =  3,
    operation_div       =  2,
    val_variable        =  1,
    val_constant        =  0,
    unexpected_res      = -1,
};

enum DIFFERENTIATOR_ERRORS {
    diff_allright           =  0,
    diff_null_ptr_to_node   = -1,
    diff_cannot_open_file   = -2,
    diff_null_ptr_to_line   = -3,

};

struct node_t {
    NODE_TYPE node_type;
    double   node_val;
    node_t * left;
    node_t * right;
    node_t * parent;
    uint64_t identifier;

};




#endif
