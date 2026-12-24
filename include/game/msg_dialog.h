#ifndef GAME_MSG_DIALOG_H
#define GAME_MSG_DIALOG_H

#include "game/vec.h"

typedef struct MsgDialog {
    unsigned char active;
    unsigned char finished;
    char pad2[0x2];
    char params[576];
    int pressedButton;
    char pad248[0x80];
    void *vtable;
} MsgDialog;

#endif
