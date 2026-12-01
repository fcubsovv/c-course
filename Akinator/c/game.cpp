#include "../h/game.h"

#define PUTS_GAME_HEADER    puts("****************************************************");\
                            puts("*******************AKINATOR GAME!*******************"); \
                            puts("****************************************************");

#define PUTS_CHOOSE_MODE    puts("###############--CHOOSE GAME REGIME--###############");
#define PUTS_GAME_MODES     puts("------------------ GAME MODES ----------------------"); \
                            puts("---> [1] Findout character & add new character");\
                            puts("---> [2] Describe character");\
                            puts("---> [3] Compare characters"); \
                            puts("---> [4] End");
#define END_AKINATOR_GAME   puts("****************************************************");\
                            puts("*******************AKINATOR END!********************"); \
                            puts("****************************************************");
#define RULES               puts("------------------ USER ANSWERS --------------------"); \
                            puts("---> [+] Positive answer");   \
                            puts("---> [-] Negative answer");   \
                            puts("---> [character name] Character name");


AKINATOR_TREE_ERRORS PutsAkinatorChooseMode (GAME_TYPE mode) {
    switch(mode) {
        case akinator_terminal_game:
            PUTS_CHOOSE_MODE
            return akinator_allright;
        case akinator_visual_game:
            AkinatorPuts("Выбери тип игры", mode);
            return akinator_allright;
        default:
            return invalid_game_type;
    }
    return invalid_game_type;
}
AKINATOR_TREE_ERRORS PutsAkinatorGameModes  (GAME_TYPE mode) {
    switch(mode) {
        case akinator_terminal_game:
            PUTS_GAME_MODES
            return akinator_allright;
        case akinator_visual_game:
            return akinator_allright;
        default:
            return invalid_game_type;
    }
    return invalid_game_type;
}
AKINATOR_TREE_ERRORS PutsGameHeader         (GAME_TYPE mode) {
    switch(mode) {
        case akinator_terminal_game:
            PUTS_GAME_HEADER
            return akinator_allright;
        case akinator_visual_game:
            AkinatorPuts("Давай я угадаю!", mode);
            return akinator_allright;
        default:
            return invalid_game_type;
    }
    return invalid_game_type;
}
AKINATOR_TREE_ERRORS PutsGameRules          (GAME_TYPE mode) {
    switch(mode) {
        case akinator_terminal_game:
            RULES
            return akinator_allright;
        case akinator_visual_game:
            AkinatorPuts("Сейчас я расскажу тебе правила игры!", mode);
            RETURN_IF_CLOSED(GetUserAnswer("", mode, continue_mode));
            AkinatorPuts("Выбирай Да - если утверждение\n про твоего героя, Нет - если нет!", mode);
            RETURN_IF_CLOSED(GetUserAnswer("", mode, continue_mode));
            AkinatorPuts("Если нужно ввести имя вводи точно\n до регистра и пробела в конце!", mode);
            RETURN_IF_CLOSED(GetUserAnswer("", mode, continue_mode));
            return akinator_allright;
        default:
            return invalid_game_type;
    }
    return invalid_game_type;
}
AKINATOR_TREE_ERRORS PutsGameEnd            (GAME_TYPE mode) {
    switch(mode) {
        case akinator_terminal_game:
            END_AKINATOR_GAME
            return akinator_allright;
        case akinator_visual_game:
            AkinatorPuts("Конец игры!", mode);
            return akinator_allright;
        default:
            return invalid_game_type;
    }
    return invalid_game_type;
}

AKINATOR_TREE_ERRORS InitAkinatorWindow() {
    InitWindow(AKINATOR_SCREEN_WIDTH, AKINATOR_SCREEN_HEIGHT, "Akinator Game");
    SetTargetFPS(60);

    Texture2D bgTexture = LoadTexture(akinator_bg_filename);
    Texture2D akinatorTexture = LoadTexture(akinator_pic_filename);

    return akinator_allright;
};


AKINATOR_TREE_ERRORS   PlayAkinatorGame (Node * TreeNode, GAME_TYPE mode) {

    char * line = (char*)calloc(256, sizeof(char));
    if (line == NULL) return error_allocating_memory;

    if (mode > akinator_visual_game || mode < akinator_terminal_game) return invalid_game_type;

    if (mode == akinator_visual_game) {
        AKINATOR_TREE_ERRORS error = FrameInit();
        if (error < 0) return error;
    }

    PutsGameHeader(mode);
    AKINATOR_TREE_ERRORS state = PutsGameRules(mode);
    if (state >= 0) state = akinator_choose_mode;

     while (state != akinator_end && state >= 0) {
        AKINATOR_TREE_ERRORS err;

        if (state == akinator_choose_mode) {
            PutsAkinatorChooseMode(mode);
            PutsAkinatorGameModes(mode);
            err = GetUserAnswer(line, mode, show_menu);
            if (err < 0) { state = err; break; }

            if      (strcmp("1", line) == 0) state = akinator_findout_add_character;
            else if (strcmp("2", line) == 0) state = akinator_describe_character;
            else if (strcmp("3", line) == 0) state = akinator_compare_character;
            else if (strcmp("4", line) == 0) state = akinator_end;
            else    AkinatorPuts("invalid mode", mode);
            continue;
        }

        err = HandleGameModes(TreeNode, state, mode);
        if (err < 0) { state = err; break; }

        if (strcmp(line, POSITIVE_ANS) != 0) state = akinator_choose_mode;
    }

    PutsGameEnd(mode);
    if (mode == akinator_visual_game) {
        if (!FrameClose()) DrawWait(1.5f);
        FrameShutdown();
    }
    return state;

};

