#ifndef GAME_POPUP_DIALOG_H
#define GAME_POPUP_DIALOG_H

#include "game/ref.h"
#include "game/layout.h"
#include "game/file_ref.h"

typedef struct PopupDialog {
    FileRef text;
    char padC[0x4];
    Layout layout;
    Layout indicator;
    Vec2A offset;
    REF(char) messages[6];
    int noPause;
    int mode;
    int state;
    int choice;
    int yesSound;
    int noSound;
    float fade;
    int layer;
    int icon1;
    int icon2;
    unsigned char hideDim;
    unsigned char motionStarted;
    char pad122[0xE];
} PopupDialog;

#endif
