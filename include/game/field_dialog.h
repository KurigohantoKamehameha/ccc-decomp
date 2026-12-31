#ifndef GAME_FIELD_DIALOG_H
#define GAME_FIELD_DIALOG_H

#include "game/ref.h"
#include "game/vec.h"

typedef struct FieldDialog {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    char popup[0x104];
    int choice;
    char pad158[0x10];
    int itemIcon;
    int secondIcon;
    char pad170[0x10];
} FieldDialog;

#endif
