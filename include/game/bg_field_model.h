#ifndef GAME_BG_FIELD_MODEL_H
#define GAME_BG_FIELD_MODEL_H

#include "game/ref.h"
#include "game/palette_anim.h"
#include "game/vec.h"

#include "game/model.h"

enum BgFieldModelFlag {
    BG_MODEL_SHOWN = 1,
    BG_MODEL_HIDDEN = 0x20
};

typedef struct BgFieldModel {
    unsigned int flags;
    char pad4[0xC];
    Model model;
    char uvAnim[0x24];
    REF(void) colorAnim;
    int f268;
    REF(void) motion;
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
