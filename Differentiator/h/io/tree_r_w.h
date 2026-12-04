#ifndef DIFFERENTIATOR_TREE_READER
#define DIFFERENTIATOR_TREE_READER
#include "../declaration.h"
#include "../../../global_utils/h/filework.h"
#include <cstddef>
#include <cstdlib>
#include <cstdio>
#include <cstring>

DIFFERENTIATOR_ERRORS        ReadTreeFromFile   (const char * filename, node_t * TreeNode) ;
DIFFERENTIATOR_ERRORS        WriteTreeToFile    (const char * filename, const node_t * TreeNode)  ;

#endif
