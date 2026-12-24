#ifndef GAME_HUD_HELP_H
#define GAME_HUD_HELP_H

typedef struct HudHelp {
    int frame;
    int side;
    int text;
    int kind;
} HudHelp;

typedef struct HudText {
    int text;
    int f4;
    int step;
    int frames;
} HudText;

#endif
