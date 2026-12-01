#include "../h/akinator-modes.h"

//__________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________

AKINATOR_TREE_ERRORS AkinatorPuts (const char * description, GAME_TYPE mode) {
    if (description == NULL) return null_ptr_to_line;
    if (mode == akinator_visual_game) {
        Font customFont = GetAkinatorFont();
        Vector2 qTextSize = MeasureTextEx(customFont, description, 26, 1);
        Rectangle questionBox = { AKINATOR_BUTTON_RIGHT_POS, 50, AKINATOR_BUTTON_WIDTH, 100 };
    }
    switch(mode) {
        case akinator_terminal_game:
            puts(description);
            return akinator_allright;
        case akinator_visual_game:
            FrameSetText(description);
            return akinator_allright;
        default:
            return invalid_game_type;
    }
    return invalid_game_type;
}


AKINATOR_TREE_ERRORS GetUserAnswer                  (char * line, GAME_TYPE mode, INPUT_MODE input_mode) {
    if (mode == akinator_terminal_game) {
        scanf(" %127[^\n]", line);
        return akinator_allright;
    }
    else if (mode == akinator_visual_game) {

        return DrawAsk(input_mode, line, 128);
    }

    return invalid_game_type;
}

//**************************************************************************************************************************************************************************************************************


static int GetTreeDebt                              (Node * TreeNode) {
    int depth = 0;
    while (TreeNode->parent != NULL) { TreeNode = TreeNode->parent; depth++; }
    return depth;
}

static Node * InnerSearchOfCharacter                (Node * TreeNode, char * character) {
    if (TreeNode->left == NULL && TreeNode->right == NULL) {
        return strcmp(TreeNode->message, character) == 0 ? TreeNode : NULL;
    }
    Node * posNode = {};
    if (TreeNode->right) {
        posNode = InnerSearchOfCharacter(TreeNode->right, character);
        if (posNode != NULL) {
            return posNode;
        }
    }
    if (TreeNode->left) {
        return InnerSearchOfCharacter(TreeNode->left, character);
    }
    return NULL;
}

static Node * FindCommonNode                        (Node * TreeNodeFirst, Node * TreeNodeSecond ) {
    if (TreeNodeFirst == NULL) return NULL;
    if (TreeNodeSecond == NULL) return NULL;

    int dep1h = GetTreeDebt(TreeNodeFirst);
    int dep2h = GetTreeDebt(TreeNodeSecond);

    while (dep1h > dep2h) { TreeNodeFirst  = TreeNodeFirst->parent;  dep1h--;  }
    while (dep2h > dep1h) { TreeNodeSecond  = TreeNodeSecond->parent;  dep2h--;  }


    while (TreeNodeFirst != TreeNodeSecond) {
        if (TreeNodeFirst->parent == NULL) return NULL;
        if (TreeNodeSecond->parent == NULL) return NULL;
        TreeNodeFirst  = TreeNodeFirst->parent;
        TreeNodeSecond = TreeNodeSecond->parent;
    }
    return TreeNodeFirst;
}

static AKINATOR_TREE_ERRORS GetNodeDescription      (Node * RootNode, Node * TreeNode, char * description) {
    if (TreeNode == NULL) return null_ptr_to_node;
    if (RootNode == TreeNode) return akinator_allright;

    Node * Parent = TreeNode->parent;
    if (Parent == NULL) return unexpected_behavior;


    if (Parent->left == TreeNode) strcat(description, "NOT ");
    strcat(description, Parent->message);
    strcat(description, ", ");

    return GetNodeDescription(RootNode, Parent, description);
}

static AKINATOR_TREE_ERRORS CompareNodesInner       (Node * TreeNodeFirst, Node * TreeNodeSecond, char * comparison_message_first, char * comparison_message_second) {

    Node * CommonNode = FindCommonNode(TreeNodeFirst, TreeNodeSecond);
    GetNodeDescription(CommonNode, TreeNodeFirst, comparison_message_first);
    GetNodeDescription(CommonNode, TreeNodeSecond, comparison_message_second);


    return akinator_allright;
}

static AKINATOR_TREE_ERRORS CompareNodes            (Node * TreeNodeFirst, Node * TreeNodeSecond, char * comparison_message) {

    char * comparison_message_first = (char *)calloc(256, sizeof(char));
    char * comparison_message_second = (char *)calloc(256, sizeof(char));

    CompareNodesInner(TreeNodeFirst, TreeNodeSecond, comparison_message_first, comparison_message_second);

    strcat(comparison_message, "The first is : ");
    strcat(comparison_message, comparison_message_first);
    strcat(comparison_message, "\n");

    strcat(comparison_message, "While the second is : ");
    strcat(comparison_message, comparison_message_second);
    strcat(comparison_message, "\n");

    return akinator_allright;
}

static AKINATOR_TREE_ERRORS FindOutCharacterInner   (Node * TreeNode, char * line, Node ** found_node, GAME_TYPE mode) {
    if (TreeNode == NULL) return null_ptr_to_node;


    if (TreeNode->left == NULL && TreeNode->right == NULL) {
        *found_node = TreeNode;
        return akinator_choose_mode;
    }
    AkinatorPuts(TreeNode->message, mode);

    RETURN_IF_CLOSED(GetUserAnswer(line, mode, yes_no_question));

    if (strcmp(line, POSITIVE_ANS) == 0) {
        if (TreeNode->right) {
            FindOutCharacterInner(TreeNode->right, line, found_node, mode);
        }
        else {
            AkinatorPuts("no way from positive", mode);
            return null_ptr_to_node;
        }
    }
    else if (strcmp(line, NEGATIVE_ANS) == 0) {
        if (TreeNode->left) {
            FindOutCharacterInner(TreeNode->left, line, found_node, mode);
        }
        else {
            AkinatorPuts("no way from negative answer", mode);
            return null_ptr_to_node;
        }

    }
    else {
        AkinatorPuts("invalid answer", mode);
        return invalid_user_input;
    }

    return unexpected_behavior;
}

//*************************************************************************************************************************************************************************************************************************************


AKINATOR_TREE_ERRORS HandleDescribingCharacterMode  (Node * TreeNode, char * line, GAME_TYPE mode) {
    char * description = (char *) calloc (512, sizeof(char));
    AkinatorPuts("Как зовут вашего этого", mode);
    RETURN_IF_CLOSED(GetUserAnswer(line, mode, insert_test));
    Node * CurNode  = {};
    CurNode = InnerSearchOfCharacter(TreeNode, line);
    if (CurNode == NULL) {
        AkinatorPuts("Я не нашла персонажа!", mode);
        GetUserAnswer(line, mode, continue_mode);
        return cannot_find_character;
    };
    GetNodeDescription(TreeNode, CurNode, description);
    AkinatorPuts(description, mode);
    RETURN_IF_CLOSED(GetUserAnswer(line, mode, continue_mode));
    return akinator_choose_mode;
}

AKINATOR_TREE_ERRORS HandleAddCharacterMode         (Node * TreeNode, char * line, GAME_TYPE mode) {
    Node * leaf_node = NULL;
    FindOutCharacterInner(TreeNode, line, &leaf_node, mode);
    char quess_message[512] =  {0};
    strcat(quess_message, "Это ваш челик: ");
    strcat(quess_message, leaf_node->message);
    strcat(quess_message, "?");
    AkinatorPuts(quess_message, mode);
    RETURN_IF_CLOSED(GetUserAnswer(line, mode, yes_no_question));

    if(strcmp(line, NEGATIVE_ANS) == 0) {
        AkinatorPuts("Вы хотите добавить своего персонажа?", mode);
        RETURN_IF_CLOSED(GetUserAnswer(line, mode, yes_no_question));
        if ( strcmp(line, NEGATIVE_ANS) == 0) return akinator_allright;
        else if (strcmp(line, POSITIVE_ANS) == 0) {
            AkinatorPuts("Какое качество верно для вашего персонажа и неверно для угаданного персонажа?", mode);
            RETURN_IF_CLOSED(GetUserAnswer(line, mode, insert_test));
            Node * parent_node = leaf_node->parent;
                if (parent_node != NULL && parent_node->left == leaf_node) {

                    Node * NewNode = (Node *)calloc(1, sizeof(Node));


                    parent_node->left = NewNode;
                    NewNode->parent = parent_node;
                    snprintf( NewNode->message, sizeof( NewNode->message), "%s", line);
                    NewNode->identifier = HashString(NewNode->message);
                    NewNode->left = leaf_node;

                    AkinatorPuts("Как зовут твоего фраерочка", mode);
                    RETURN_IF_CLOSED(GetUserAnswer(line, mode, insert_test));
                    Node * NewCharNode = (Node *)calloc(1, sizeof(Node));

                    snprintf( NewCharNode->message, sizeof( NewCharNode->message), "%s", line);
                    NewCharNode->identifier = HashString(NewCharNode->message);
                    NewNode->right = NewCharNode;
                    NewCharNode->parent = NewNode;
                    leaf_node->parent = NewNode;

                } else if (leaf_node->parent != NULL && leaf_node->parent->right == leaf_node) {
                    Node * NewNode = (Node *)calloc(1, sizeof(Node));

                    NewNode->parent = leaf_node->parent;
                    snprintf( NewNode->message, sizeof( NewNode->message), "%s", line);
                    NewNode->identifier = HashString(NewNode->message);
                    NewNode->left = leaf_node;
                    AkinatorPuts("Как зовут твоего фраерочка", mode);
                    RETURN_IF_CLOSED(GetUserAnswer(line, mode, insert_test));
                    Node * NewCharNode = (Node *)calloc(1, sizeof(Node));

                    snprintf( NewCharNode->message, sizeof( NewCharNode->message), "%s", line);
                    NewCharNode->identifier = HashString(NewCharNode->message);
                    NewCharNode->parent = NewNode;
                    NewNode->right = NewCharNode;
                    leaf_node->parent->right = NewNode;
                    leaf_node->parent = NewNode;
                } else {
                    Node * NewNode = (Node *)calloc(1, sizeof(Node));

                    NewNode->parent = leaf_node->parent;
                    snprintf( NewNode->message, sizeof( NewNode->message), "%s", line);
                    NewNode->identifier = HashString(NewNode->message);
                    NewNode->left = leaf_node;
                    AkinatorPuts("Как зовут твоего фраерочка", mode);
                    RETURN_IF_CLOSED(GetUserAnswer(line, mode, insert_test));
                    Node * NewCharNode = (Node *)calloc(1, sizeof(Node));

                    snprintf( NewCharNode->message, sizeof( NewCharNode->message), "%s", line);
                    NewCharNode->identifier = HashString(NewCharNode->message);
                    NewCharNode->parent = NewNode;
                    NewNode->right = NewCharNode;
                    leaf_node->parent = NewNode;

                }
        } else {
            AkinatorPuts("хуйню пишешь сорян", mode);
            return akinator_allright;
        }


    }
    return akinator_choose_mode;
}

AKINATOR_TREE_ERRORS HandleCompareCharactersMode    (Node * TreeNode, char * line, GAME_TYPE mode) {

    AkinatorPuts("Как зовут первого типа", mode);

    RETURN_IF_CLOSED(GetUserAnswer(line, mode, insert_test));

    Node * CurNode1 = {};
    CurNode1 = InnerSearchOfCharacter(TreeNode, line);
    if (CurNode1 == NULL) {
        AkinatorPuts("Не нашли фраера", mode);
        RETURN_IF_CLOSED(GetUserAnswer(line, mode, continue_mode));
        return null_ptr_to_node;

        };

    AkinatorPuts("А второго как зовут", mode);

    RETURN_IF_CLOSED(GetUserAnswer(line, mode, insert_test));

    Node * CurNode2 = {};
    CurNode2 = InnerSearchOfCharacter(TreeNode, line);

    if (CurNode2 == NULL){
        AkinatorPuts("Не нашли фраера", mode);
        RETURN_IF_CLOSED(GetUserAnswer(line, mode, continue_mode));
        return null_ptr_to_node;
    };

    CompareNodes(CurNode1, CurNode2, line);

    AkinatorPuts(line, mode);
    RETURN_IF_CLOSED(GetUserAnswer(line, mode, continue_mode));

    return akinator_choose_mode;
}

//________________________________________________________________________________________________________________________________________________________________________________________________________________________

AKINATOR_TREE_ERRORS HandleGameModes                (Node * TreeNode, AKINATOR_TREE_ERRORS MODE, GAME_TYPE mode) {

    char * answer = (char *) calloc (512, sizeof(char));
    AKINATOR_TREE_ERRORS error = AKINATOR_MODES_HANDLERS[MODE-1].handler(TreeNode, answer, mode);

    free(answer);
    return error == akinator_window_closed ? error : akinator_allright;
}
