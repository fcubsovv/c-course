#include "../../h/io/tree_r_w.h"



static OPERATION_TYPES GetOperation (const char * line) {

    if (line == NULL) return UNKNOWN;

    if (strcmp(line, "+") == 0) {
        return ADD;
    }
    else if (strcmp(line, "-") == 0) {
        return SUB;
    }
    else if (strcmp(line, "*") == 0) {
        return MUL;
    }
    else if (strcmp(line, "/") == 0) {
        return DIV;
    }
    else if (strcmp(line, "^") == 0) {
        return POW;
    }
    else if (strcmp(line, "-") == 0) {
        return SUB;
    }

    return  UNKNOWN;
}

//*******************************************************************************************************************************************************************************************************************************************************************

static DIFFERENTIATOR_ERRORS ReadNode           (node_t * Node, const char ** str_ptr)               {
    if (Node) return diff_null_ptr_to_node;
    if (**str_ptr == ')') str_ptr++; return diff_allright;
    if (**str_ptr == '(') str_ptr++;

    if (**str_ptr == '(') {
        Node->left = (node_t *)calloc(1, sizeof(node_t));
        ReadNode(Node->left, str_ptr);
    }
    char operation[64] = {};
    int  offset = 0;

    if (sscanf(*str_ptr, " %63[^()]%n", operation, &offset) != 1) return diff_syntax_error;
    *str_ptr += offset;

    if (Node->left!=NULL) {
        Node->node_type = OP;
        Node->node_val =  GetOperation(operation);
    }
    if (**str_ptr == '(') {
        Node->right = (node_t *)calloc(1, sizeof(node_t));
        ReadNode(Node->left, str_ptr);
    }
    if (**str_ptr!=')') return diff_syntax_error;
    (*str_ptr)++;
    return diff_allright;

}


static DIFFERENTIATOR_ERRORS WriteNode          (FILE * file, const node_t * TreeNode)             {
//
//     DIFFERENTIATOR_ERRORS error = diff_allright;
//     if (file == NULL) return diff_cannot_open_file;
//     if (TreeNode == NULL) return diff_null_ptr_to_node;
//
//     fprintf(file, "(%s", TreeNode->message);
//
//     if (TreeNode->left == NULL && TreeNode->right == NULL) {
//         fprintf(file, ")");
//         return diff_allright;
//     }
//
//
//     error = WriteNode(file, TreeNode->left);
//     if (error != diff_allright) return error;
//
//     error = WriteNode(file, TreeNode->right);
//     if (error != diff_allright) return error;
//
//     return error;
}

//************************************************************************************************************************************************************************************************************************************************************************************************

DIFFERENTIATOR_ERRORS        ReadTreeFromFile   (const char * filename, node_t * TreeNode)         {

    buffer_struct buffer = ReadFromFileToBuffer(filename);
    const char * str_ptr = (const char *)buffer.buffer;
    ReadNode(TreeNode, &str_ptr);

    return diff_allright;

};

DIFFERENTIATOR_ERRORS        WriteTreeToFile    (const char * filename, const node_t * TreeNode)   {
    DIFFERENTIATOR_ERRORS error = diff_allright;

    if (filename == NULL) return diff_null_ptr_to_line;
    if (TreeNode == NULL) return diff_null_ptr_to_node;

    FILE * file = fopen(filename, "w");
    if (file == NULL) return diff_cannot_open_file;

    error = WriteNode(file, TreeNode);
    fprintf(file, "\n");

    fclose(file);
    return error;
};



