#include "../../h/io/tree_dump.h"
#include <cstddef>
#include <cstdio>
#include <cstdlib>

//**************************************************************************************************************************************************************************************************************

static int identifier = 0;

static char * return_message (node_t * Node) {
    if (Node->node_type == OP || Node->node_type == VAR) {
        return (char*)&(Node->node_val);
    }
    if (Node->node_type == NUM) {
        char * str = (char *)calloc(12, sizeof(char));
        snprintf(str, sizeof(str), "%lg", Node->node_val);
        printf("String: %s\n", str);
        return str;
    }
    return "error";
}


static DIFFERENTIATOR_ERRORS fPrintfNode (node_t * TreeNode, FILE *fileopen) {
    if (TreeNode == NULL || fileopen == NULL) return diff_null_ptr_to_node;


    fprintf(fileopen, "Node%llu [label=\"{ %s | { <left> no | <right> yes } | id: %llu }\"];\n",
            TreeNode->identifier, return_message(TreeNode), TreeNode->identifier);


    if (TreeNode->left) {
        fprintf(fileopen, "Node%llu:left -> Node%llu [color=blue];\n",
                TreeNode->identifier, TreeNode->left->identifier);
        fPrintfNode(TreeNode->left, fileopen);
    }
    if (TreeNode->right) {
        fprintf(fileopen, "Node%llu:right -> Node%llu [color=green];\n",
                TreeNode->identifier, TreeNode->right->identifier);
        fPrintfNode(TreeNode->right, fileopen);
    }


    if (TreeNode->parent) {
        fprintf(fileopen, "Node%llu -> Node%llu [color=red, style=dashed];\n",
                TreeNode->identifier, TreeNode->parent->identifier);
    }

    return diff_allright;
}

//**************************************************************************************************************************************************************************************************************

DIFFERENTIATOR_ERRORS CreateTreeGraph    (node_t * TreeNode) {
    if (TreeNode == NULL) return diff_null_ptr_to_node;
    const char * message = return_message(TreeNode);
    FILE * fileopen = fopen("graph.dot", "w");
    if(fileopen == NULL) return diff_cannot_open_file;
    fprintf(fileopen, "digraph RoundedSplitGraph {\n");
    fprintf(fileopen, "rankdir=TB;\n");
    fprintf(fileopen, "node [shape=Mrecord, style=filled, fillcolor=\"#f9f9f9\", color=\"#2c3e50\", fontname=\"Arial\", fontsize=11];\n");

    fPrintfNode(TreeNode, fileopen);

    fprintf(fileopen, "}\n");
    fclose(fileopen);
    const char * command2 = "dot -Tpng graph.dot -o graph.png";
    int status2 = system(command2);
    return diff_allright;
}
