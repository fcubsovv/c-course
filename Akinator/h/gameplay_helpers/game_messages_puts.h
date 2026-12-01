#ifndef AKINATOR_MESSAGES_PUTS
#define AKINATOR_MESSAGES_PUTS
#include "../../h/gameplay_helpers/game_modes.h"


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


AKINATOR_ERRORS PutsAkinatorChooseMode (GAME_TYPE mode);
AKINATOR_ERRORS PutsAkinatorGameModes  (GAME_TYPE mode);
AKINATOR_ERRORS PutsGameHeader         (GAME_TYPE mode);
AKINATOR_ERRORS PutsGameRules          (GAME_TYPE mode);
AKINATOR_ERRORS PutsGameEnd            (GAME_TYPE mode);


#endif
