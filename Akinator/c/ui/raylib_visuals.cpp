#include "../../h/ui/raylib_visuals.h"

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

frame_params FRAME = {};

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

static Rectangle DrawFrame          () {
    float dt = GetFrameTime();

    FRAME.akinator_x += (50.0f - FRAME.akinator_x) * 4.5f * dt;
    FRAME.akinator_alpha = fminf(1.0f, FRAME.akinator_alpha + 1.2f*dt);
    ClearBackground(RAYWHITE);

    DrawTexturePro(FRAME.bg,
            Rectangle{0,0, (float)FRAME.bg.width, (float)FRAME.bg.height},
            Rectangle{0,0, (float)AKINATOR_SCREEN_WIDTH, (float)AKINATOR_SCREEN_HEIGHT},
            Vector2{0, 0}, 0.0f, WHITE);
    DrawTexture(FRAME.akinator, FRAME.akinator_x, 80, Fade(WHITE, FRAME.akinator_alpha));

    Vector2 ts = MeasureTextEx(FRAME.font, FRAME.akinator_text, 26, 1);
    float space_horisontal = 20.0f;
    float space_vertical = 10.0f;

    float box_width  = ts.x + space_horisontal;
    float box_height = ts.y + space_vertical;

    Rectangle box = { AKINATOR_SCREEN_WIDTH-box_width-80, box_height, box_width, fmaxf(100.0f, ts.y + 40) };
    DrawRectangleRounded(Rectangle{box.x + 4, box.y + 4, box.width, box.height}, 0.25f, 12, Fade(BLACK, 0.3f));
    DrawRectangleRounded(box, 0.25f, 12, parchmentBg);
    DrawRectangleRoundedLinesEx(box, 0.25f, 12, 3.0f, borderBrown);
    DrawTextEx(FRAME.font, FRAME.akinator_text,
        Vector2{box.x + (box.width - ts.x) / 2, box.y + (box.height - ts.y) / 2},
        26, 1, borderBrown);
    return box;
}

static bool      DrawButton         (Rectangle rec, const char * label) {
    if (strcmp(label, "НЕТ") == 0) {
        rec.y += rec.height * 2.0f;
    }

    bool hover = CheckCollisionPointRec(GetMousePosition(), rec);
    bool down = hover && IsMouseButtonDown(MOUSE_BUTTON_LEFT);

    Rectangle bottom = rec;
    Color top = goldTop;
    Color bot = goldBottom;

    if (hover) {
        if (down) {
            bottom.y += 3;
            top = goldBottom;
            bot = goldTop;
        } else {
            top = hoverTop;
            bot = hoverBottom;
        }
    }

    DrawRectangleRounded(Rectangle{rec.x, rec.y + 5, rec.width, rec.height}, 0.4f, 12, Fade(BLACK, 0.4f));
    DrawRectangleRounded(bottom, 0.4f, 12, bot);


    DrawRectangleGradientV((int)bottom.x, (int)bottom.y, (int)bottom.width, (int)bottom.height, top, bot);

    DrawRectangleRoundedLinesEx(bottom, 0.4f, 12, 3.0f, borderBrown);

    Vector2 ts = MeasureTextEx(FRAME.font, label, 30, 1);
    DrawTextEx(FRAME.font, label, Vector2{bottom.x + (bottom.width - ts.x) / 2, bottom.y + (bottom.height - ts.y) / 2}, 30, 1, borderBrown);

    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static bool      DrawTextInput      (Rectangle field, char * out, size_t capacity) {
    size_t len = strlen(out);
    int ch = 0;
    while ((ch = GetCharPressed()) > 0) {
        int bytes = 0;
        const char * u = CodepointToUTF8(ch, &bytes);
        if (len + bytes < capacity && MeasureTextEx(FRAME.font, out, 28, 1).x < field.width - 40) {
            memcpy(out + len, u, bytes);
            len += bytes;
            out[len] = '\0';
        }
    }
    if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) {
        while (len > 0 && ((unsigned char)out[len - 1] & 0xC0) == 0x80) len--;
        if (len > 0) len--;
        out[len] = '\0';
    }

    DrawRectangleRounded(field, 0.3f, 12, parchmentBg);
    DrawRectangleRoundedLinesEx(field, 0.3f, 12, 3.0f, borderBrown);
    char * shown = (char *)calloc(capacity+2, sizeof(char));
    snprintf(shown, capacity+2, "%s", out);
    DrawTextEx(FRAME.font, shown, Vector2{field.x + 15, field.y + 12}, 28, 1, borderBrown);

    bool ok = DrawButton(Rectangle{field.x, field.y + 75, field.width, 65}, "OK");
    free(shown);
    return (ok || IsKeyPressed(KEY_ENTER)) && len > 0;
}

static Rectangle GetButtotRectangle (Rectangle rec, int i) {
    return Rectangle{ AKINATOR_BUTTON_RIGHT_POS, rec.y + rec.height + 25 + i * 80.0f, AKINATOR_BUTTON_WIDTH, 65 };
}

//*************************************************************************************************************************************************************************************************************************************************************************************************************************************


Font GetAkinatorFont() {

    int codepoints[512] = { 0 };
    int count = 0;
    for (int i = 32; i <= 126; i++) codepoints[count++] = i;
    for (int i = 1024; i <= 1105; i++) codepoints[count++] = i;

    Font customFont = LoadFontEx("assets/font.ttf", 36, codepoints, count);
    SetTextureFilter(customFont.texture, TEXTURE_FILTER_BILINEAR);
    return customFont;
}

int FrameClose() {
    return FRAME.closed;
}

//________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________________

AKINATOR_ERRORS FrameInit                                                    () {
    if (FRAME.inited) return akinator_allright;

    InitWindow(AKINATOR_SCREEN_WIDTH, AKINATOR_SCREEN_HEIGHT, "gamaj u akinatara");

    SetTargetFPS(60);

    FRAME.font     = GetAkinatorFont();
    FRAME.bg       = LoadTexture(akinator_bg_filename);
    FRAME.akinator = LoadTexture(akinator_pic_filename);
    FRAME.akinator_x = -300.0f;
    FRAME.akinator_alpha = 0.0f;
    FRAME.inited = 1;

    return akinator_allright;
}

AKINATOR_ERRORS FrameShutdown                                                () {
    if (FRAME.inited == 0) return akinator_allright;
    UnloadFont(FRAME.font);
    UnloadTexture(FRAME.bg);
    UnloadTexture(FRAME.akinator);
    CloseWindow();
    FRAME.inited = 0;
    return akinator_allright;
}

AKINATOR_ERRORS FrameSetText                                (const char * text) {
    snprintf(FRAME.akinator_text, sizeof(FRAME.akinator_text), "%s", text);
    return akinator_allright;
}

AKINATOR_ERRORS InitAkinatorWindow() {
    InitWindow(AKINATOR_SCREEN_WIDTH, AKINATOR_SCREEN_HEIGHT, "Akinator Game");
    SetTargetFPS(60);

    Texture2D bgTexture = LoadTexture(akinator_bg_filename);
    Texture2D akinatorTexture = LoadTexture(akinator_pic_filename);

    return akinator_allright;
};

AKINATOR_ERRORS DrawAsk   (INPUT_MODE input_mode, char * text, size_t nsymbols) {
    while(1) {
        if (WindowShouldClose()) {
            FRAME.closed = 1;
            return akinator_window_closed;
        }
        int finished = 0;
        BeginDrawing();
        Rectangle frame = DrawFrame();
        switch (input_mode) {
            case yes_no_question:
                if (DrawButton(GetButtotRectangle(frame, 0), "ДА")) {
                    snprintf(text, nsymbols, "%s", POSITIVE_ANS);
                    finished = 1;
                    }
                if (DrawButton(GetButtotRectangle(frame, 0), "НЕТ")) {
                    snprintf(text, nsymbols, "%s", NEGATIVE_ANS);
                    finished = 1;
                    }
                break;
            case insert_test:
                finished = DrawTextInput(GetButtotRectangle(frame, 0), text, nsymbols);
                break;
            case show_menu:
                for (int i = 0; i < 4; i++) {
                    if (DrawButton(GetButtotRectangle(frame, i), LABEL_CODES[i].label)) {
                    snprintf(text, nsymbols, "%s", LABEL_CODES[i].code);
                    finished = true;
                    }
                }
                break;
            case continue_mode:
                finished = DrawButton(GetButtotRectangle(frame, 0), "->");
                break;
            default:
                return invalid_input_type;
        }

        EndDrawing();
        if (finished == 1) return akinator_allright;
    }
    return akinator_allright;
}

AKINATOR_ERRORS DrawWait                                       (double seconds) {
   double end = GetTime() + seconds;
    while (GetTime() < end) {
        if (WindowShouldClose()) {
            FRAME.closed = true;
            return akinator_window_closed;
        }
        BeginDrawing();
        DrawFrame();
        EndDrawing();
    }


    return akinator_allright;
}



