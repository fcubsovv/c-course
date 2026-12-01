#include "h/tree_declaration.h"
#include "h/tree-reader.h"
#include "h/game.h"

int main(void) {
    Node TreeNode = {};

    ReadTreeFromFile("test-data/clash-graph.txt", &TreeNode);

    CreateTreeGraph (&TreeNode) ;

      PlayAkinatorGame(&TreeNode, akinator_visual_game);

    CreateTreeGraph (&TreeNode) ;
    return 0;
}
