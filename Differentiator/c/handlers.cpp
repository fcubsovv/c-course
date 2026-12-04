#include "../h/handlers.h"



node_t * GetDerivative(const node_t * Node) {

    switch(Node->node_type) {
        case OP:
            switch((int)Node->node_val) {
                case ADD: CREATE_ADD_NODE(GetDerivative(Node->left), GetDerivative(Node->right));
                case SUB: CREATE_SUB_NODE(GetDerivative(Node->left), GetDerivative(Node->right));
                case MUL: CREATE_ADD_NODE(CREATE_MUL_NODE(GetDerivative(Node->left), Node->right), CREATE_MUL_NODE(GetDerivative(Node->right), Node->left));
                case DIV: CREATE_DIV_NODE(CREATE_SUB_NODE(CREATE_MUL_NODE(GetDerivative(Node->left), Node->right), CREATE_MUL_NODE(GetDerivative(Node->right), Node->left)), CREATE_MUL_NODE(Node->right,Node->right));
                default:
                    puts("unknown operation in GetDerivative");
                    return {};
            }
            break;
        case VAR:
            return CREATE_NUM_NODE(1);
            break;
        case NUM:
            return CREATE_NUM_NODE(0);
            break;
        case UNEXPECTED_RES:
            puts("case UNEXPECTED_RES in GetDerivative");
            break;
        default:
            puts("unexpected nodetype in GetDerivative");
    }

    return {};

}
