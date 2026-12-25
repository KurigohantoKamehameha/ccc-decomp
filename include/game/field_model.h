#ifndef GAME_FIELD_MODEL_H
#define GAME_FIELD_MODEL_H

#include "game/model.h"
#include "game/palette_anim.h"
#include "game/vec.h"

typedef struct FieldModelInstance {
    Model model;
    char used;
    char pad231[0xF];
} FieldModelInstance;

typedef struct FieldModel {
    FieldModelInstance *models;
    char name[32];
    char uvAnim[0x20];
    char pad44[0x4];
    void *colorAnim;
    char pad4C[0x4];
    void *motion;
    char pad54[0x4];
    char materialAnim[0xC];
    void *motions;
    char pad68[0x8];
    PaletteAnim paletteAnim;
    int category;
    int modelCount;
    int flags;
} FieldModel;

#endif
