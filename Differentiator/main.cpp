#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "h/io/tree_r_w.h"
#include "h/declaration.h"
int main() {
    srand((unsigned int)time(NULL));
    node_t TreeNode = {};
    ReadTreeFromFile("test-data/simple", &TreeNode);

    return 0;
}
