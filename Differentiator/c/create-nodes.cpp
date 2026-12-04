#include "../h/create-nodes.h"
#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


node_t * CreateNode(NODE_TYPE node_type, double node_val, node_t * left, node_t * right) {
    //add node hashing for identifier

    node_t * NewNode = (node_t *)calloc(1, sizeof(node_t));
    NewNode->node_type = UNEXPECTED_RES;

    if (node_type <= UNEXPECTED_RES || node_type > OP) return  NewNode;

    NewNode->node_type = node_type;
    NewNode->node_val  = node_val;
    NewNode->left      = left;
    NewNode->right     = right;

    return NewNode;
}
