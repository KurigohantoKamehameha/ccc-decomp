#ifndef GAME_FIELD_MAP_H
#define GAME_FIELD_MAP_H

#include "game/ref.h"
#include "game/bg_field_model.h"
#include "game/script_state.h"

typedef struct FieldMap {
    REF(BgFieldModel) models;
    REF(Script) script;
    unsigned char hideEffects;
    char pad9[0x3];
    char bgParams[0x38];
    int bloom[4];
    int modelColors[3];
    int fadeLength;
    int fadeTime;
    int fadeFrom;
    int fadeTo;
    int color;
    REF(void) extraFile;
    int mapId;
    REF(void) vtable;
} FieldMap;

#endif
