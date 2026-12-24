#ifndef GAME_BATTLE_PROP_H
#define GAME_BATTLE_PROP_H

#include "game/field_model.h"
#include "game/motion_pak.h"

typedef struct BattleProp {
    FieldModel *model;
    MotionPak *motions;
    int motionIndex;
    unsigned char updated;
    unsigned char visible;
} BattleProp;

#endif
