#include "../../h/io/tree_r_w.h"
#include <stdexcept>



static NODE_TYPE GetOperationType (const char * line) {

    if (line == NULL) return unexpected_res;

    if (strcmp(line, "+") == 0) {
        return operation_add;
    }
    else if (strcmp(line, "-") == 0) {
        return operation_sub;
    }
    else if (strcmp(line, "*") == 0) {
        return operation_mul;
    }
    else if (strcmp(line, "/") == 0) {
        return operation_div;
    }
    else if (strcmp(line, "^") == 0) {
        return operation_power;
    }
    else if (strcmp(line, "-") == 0) {
        return operation_sub;
    }

    return  unexpected_res;
}

//*******************************************************************************************************************************************************************************************************************************************************************

static DIFFERENTIATOR_ERRORS ReadNode           (diffnode_t * TreeNode, char ** str_ptr)               {
    if (TreeNode == NULL) return diff_null_ptr_to_node;
    int offset = 0;
    char buffer[512] = {0};
    sscanf(*str_ptr, " (%256[^()]%n", buffer, &offset);
    TreeNode->identifier = HashString(buffer);
    (*str_ptr)+=offset;
    if ((**str_ptr) == ')') {
        (*str_ptr)++;
        return diff_allright;
    }
    else {
        TreeNode->left = (diffnode_t*)calloc(1, sizeof(diffnode_t));
        TreeNode->left->parent = TreeNode;

        DIFFERENTIATOR_ERRORS err = ReadNode(TreeNode->left, str_ptr);

        TreeNode->right = (diffnode_t*)calloc(1, sizeof(diffnode_t));
        TreeNode->right->parent = TreeNode;
        err = ReadNode(TreeNode->right, str_ptr);

        if ((**str_ptr) == ')') {
            (*str_ptr)++;
            return diff_allright;
        }

    }
    return diff_allright;
}

static DIFFERENTIATOR_ERRORS WriteNode          (FILE * file, const diffnode_t * TreeNode)             {

    DIFFERENTIATOR_ERRORS error = diff_allright;
    if (file == NULL) return diff_cannot_open_file;
    if (TreeNode == NULL) return diff_null_ptr_to_node;

    fprintf(file, "(%s", TreeNode->message);

    if (TreeNode->left == NULL && TreeNode->right == NULL) {
        fprintf(file, ")");
        return diff_allright;
    }


    error = WriteNode(file, TreeNode->left);
    if (error != diff_allright) return error;

    error = WriteNode(file, TreeNode->right);
    if (error != diff_allright) return error;

    return error;
}

//************************************************************************************************************************************************************************************************************************************************************************************************

DIFFERENTIATOR_ERRORS        ReadTreeFromFile   (const char * filename, diffnode_t * TreeNode)         {

    FILE * file = fopen(filename, "r");
    if (file == NULL) return diff_cannot_open_file;
    char * line = (char*)calloc(128,sizeof(char));
    int offset = 0;

    buffer_struct buffer = ReadFromFileToBuffer(filename);
    char * str_ptr = (char *)buffer.buffer;
    int identifier = 0;
    ReadNode(TreeNode, &str_ptr);

    return diff_allright;

};

DIFFERENTIATOR_ERRORS        WriteTreeToFile    (const char * filename, const diffnode_t * TreeNode)   {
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



