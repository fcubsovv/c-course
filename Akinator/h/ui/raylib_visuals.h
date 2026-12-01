#ifndef AKINATOR_PAINTER_
#define AKINATOR_PAINTER_
#include <cstddef>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "raylib.h"
#include "../tree_declaration.h"

#define AKINATOR_SCREEN_WIDTH 1000
#define AKINATOR_SCREEN_HEIGHT 600

#define AKINATOR_BUTTON_WIDTH 320.0f
#define AKINATOR_BUTTON_HEIGHT 65.0f
#define AKINATOR_BUTTON_RIGHT_POS 600.0f
#define AKINATOR_BUTTON_UP_POS 180.0f
#define AKINATOR_BUTTON_SPACE 85.0f

const char * const akinator_bg_filename  = "assets/bg.png";
const char * const akinator_pic_filename = "assets/akinator.png";

static const Color borderBrown          = {  92,  50,  15, 255 };
static const Color parchmentBg          = { 255, 248, 225, 235 };
static const Color goldTop              = { 255, 223, 115, 255 };
static const Color goldBottom           = { 230, 150,  30, 255 };
static const Color hoverTop             = { 255, 240, 160, 255 };
static const Color hoverBottom          = { 245, 175,  50, 255 };

struct frame_params {
    Font font;
    Texture2D bg;
    Texture2D akinator;
    float akinator_x;
    float akinator_alpha;
    char akinator_text[1024];
    int inited;
    int closed;
};

struct LabelCode {
    const char * label;
    const char * code;
};

const LabelCode LABEL_CODES[4] = {
    {"угадай или добавь",   "1"},
    {"опиши",               "2"},
    {"сравни",              "3"},
    {"пака",                "4"},
};

enum INPUT_MODE {
    yes_no_question     = 0,
    insert_test         = 1,
    show_menu           = 2,
    continue_mode       = 3,
};


Font    GetAkinatorFont();
int     FrameClose();

AKINATOR_ERRORS DrawAsk        (INPUT_MODE input_mode, char * text, size_t nsymbols);
AKINATOR_ERRORS DrawWait       (double seconds) ;
AKINATOR_ERRORS FrameInit      ();
AKINATOR_ERRORS FrameShutdown  ();
AKINATOR_ERRORS FrameSetText   (const char * text);
AKINATOR_ERRORS InitAkinatorWindow();


#endif
