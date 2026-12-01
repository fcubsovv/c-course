#ifndef TREE_READER
#define TREE_READER
#include <stdio.h>
#include <cstdlib>
#include "../tree_declaration.h"
#include "../utils/helpers.h"
#include "../../../global_utils/h/filework.h"
#include "tree-dumpers.h"

AKINATOR_ERRORS ReadTreeFromFile   (const char * filename, Node * TreeNode);
AKINATOR_ERRORS WriteTreeToFile    (const char * filename, const Node * TreeNode);

#endif
