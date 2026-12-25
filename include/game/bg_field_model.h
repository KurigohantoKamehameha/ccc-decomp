#ifndef GAME_BG_FIELD_MODEL_H
#define GAME_BG_FIELD_MODEL_H

#include "game/palette_anim.h"
#include "game/vec.h"

#include "game/model.h"

typedef struct BgFieldModel {
    unsigned int flags;
    char pad4[0xC];
    Model model;
    char uvAnim[0x24];
    void *colorAnim;
    int f268;
    void *motion;
    int motionId;
    char materialAnim[0xC];
    PaletteAnim paletteAnim;
    int fadeActive;
    int fadeDuration;
    int fadeTime;
    float fadeFrom;
    float fadeTo;
    int color;
    char pad6B8[0x8];
} BgFieldModel;

#endif
