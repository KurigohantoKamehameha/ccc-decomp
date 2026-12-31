#ifndef GAME_IF_MODEL_H
#define GAME_IF_MODEL_H

#include "game/ref.h"


typedef struct IfModel {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    int mob;
    int modelId;
    int state;
    int loop;
    int priority;
} IfModel;

#endif
