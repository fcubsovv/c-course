#ifndef DIFFERENTIATOR_CREATE_NODES
#define DIFFERENTIATOR_CREATE_NODES
#include "declaration.h"

node_t * CreateNode(NODE_TYPE node_type, double node_val, node_t * left, node_t * right);

#define CREATE_NUM_NODE(x) CreateNode(NUM, x, NULL, NULL)
#define CREATE_VAR_NODE(x) CreateNode(VAR, (double)x, NULL, NULL)

#define CREATE_ADD_NODE(x,y) CreateNode(OP, (double)ADD, x, y)
#define CREATE_SUB_NODE(x,y) CreateNode(OP, (double)SUB, x, y)
#define CREATE_MUL_NODE(x,y) CreateNode(OP, (double)MUL, x, y)
#define CREATE_DIV_NODE(x,y) CreateNode(OP, (double)DIV, x, y)


#endif
