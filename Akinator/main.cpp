#include "h/tree_declaration.h"
#include "h/io/r_w_tree.h"
#include "h/game.h"

const char * data_file = "test-data/clash-graph.txt";

int main(void) {
    Node TreeNode = {};

    ReadTreeFromFile(data_file, &TreeNode);

    CreateTreeGraph (&TreeNode) ;

      PlayAkinatorGame(&TreeNode, akinator_visual_game);

    CreateTreeGraph (&TreeNode) ;
    WriteTreeToFile(data_file, &TreeNode);
    return 0;
}
