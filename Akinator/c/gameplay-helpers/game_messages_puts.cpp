#include "../../h/gameplay_helpers/game_messages_puts.h"



AKINATOR_ERRORS PutsAkinatorChooseMode (GAME_TYPE mode) {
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
AKINATOR_ERRORS PutsAkinatorGameModes  (GAME_TYPE mode) {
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
AKINATOR_ERRORS PutsGameHeader         (GAME_TYPE mode) {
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
AKINATOR_ERRORS PutsGameRules          (GAME_TYPE mode) {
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
AKINATOR_ERRORS PutsGameEnd            (GAME_TYPE mode) {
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


