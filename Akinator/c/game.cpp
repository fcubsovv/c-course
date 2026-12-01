#include "../h/game.h"
#include "../h/gameplay_helpers/game_messages_puts.h"

AKINATOR_ERRORS   PlayAkinatorGame (Node * TreeNode, GAME_TYPE mode) {

    char * line = (char*)calloc(256, sizeof(char));
    if (line == NULL) return error_allocating_memory;

    if (mode > akinator_visual_game || mode < akinator_terminal_game) return invalid_game_type;

    if (mode == akinator_visual_game) {
        AKINATOR_ERRORS error = FrameInit();
        if (error < 0) return error;
    }

    PutsGameHeader(mode);
    AKINATOR_ERRORS state = PutsGameRules(mode);
    if (state >= 0) state = akinator_choose_mode;

     while (state != akinator_end && state >= 0) {
        AKINATOR_ERRORS err;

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

