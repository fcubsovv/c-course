#include "../../h/io/r_w_tree.h"


//*******************************************************************************************************************************************************************************************************************************************************************

static AKINATOR_ERRORS ReadNode           (Node * TreeNode, char ** str_ptr)               {
    if (TreeNode == NULL) return null_ptr_to_node;
    int offset = 0;
    sscanf(*str_ptr, " (%256[^()]%n", TreeNode->message, &offset);
    TreeNode->identifier = HashString(TreeNode->message);
    (*str_ptr)+=offset;
    if ((**str_ptr) == ')') {
        (*str_ptr)++;
        return akinator_allright;
    }
    else {
        TreeNode->left = (Node*)calloc(1, sizeof(Node));
        TreeNode->left->parent = TreeNode;

        AKINATOR_ERRORS err = ReadNode(TreeNode->left, str_ptr);

        TreeNode->right = (Node*)calloc(1, sizeof(Node));
        TreeNode->right->parent = TreeNode;
        err = ReadNode(TreeNode->right, str_ptr);

        if ((**str_ptr) == ')') {
            (*str_ptr)++;
            return akinator_allright;
        }

    }
    return akinator_allright;
}

static AKINATOR_ERRORS WriteNode          (FILE * file, const Node * TreeNode)             {

    AKINATOR_ERRORS error = akinator_allright;
    if (file == NULL) return akinator_cannot_open_file;
    if (TreeNode == NULL) return null_ptr_to_node;

    fprintf(file, "(%s", TreeNode->message);

    if (TreeNode->left == NULL && TreeNode->right == NULL) {
        fprintf(file, ")");
        return akinator_allright;
    }


    error = WriteNode(file, TreeNode->left);
    if (error != akinator_allright) return error;

    error = WriteNode(file, TreeNode->right);
    if (error != akinator_allright) return error;

    return error;
}

//************************************************************************************************************************************************************************************************************************************************************************************************

AKINATOR_ERRORS        ReadTreeFromFile   (const char * filename, Node * TreeNode)         {

    FILE * file = fopen(filename, "r");
    if (file == NULL) return akinator_cannot_open_file;
    char * line = (char*)calloc(128,sizeof(char));
    int offset = 0;

    buffer_struct buffer = ReadFromFileToBuffer(filename);
    char * str_ptr = (char *)buffer.buffer;
    int identifier = 0;
    ReadNode(TreeNode, &str_ptr);

    return akinator_allright;

};

AKINATOR_ERRORS        WriteTreeToFile    (const char * filename, const Node * TreeNode)   {
    AKINATOR_ERRORS error = akinator_allright;

    if (filename == NULL) return null_ptr_to_line;
    if (TreeNode == NULL) return null_ptr_to_node;

    FILE * file = fopen(filename, "w");
    if (file == NULL) return akinator_cannot_open_file;

    error = WriteNode(file, TreeNode);
    fprintf(file, "\n");

    fclose(file);
    return error;
};

