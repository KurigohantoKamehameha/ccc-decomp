#ifndef GAME_FIELD_MODEL_H
#define GAME_FIELD_MODEL_H

#include "game/ref.h"
#include "game/model.h"
#include "game/palette_anim.h"
#include "game/vec.h"

enum FieldModelFlag {
    FIELD_MODEL_ANIMATED_PARTS = 1,
    FIELD_MODEL_MATERIAL_ANIM = 2
};

enum FieldModelLoadFlag {
    FIELD_MODEL_LOAD_UV_ANIM = 1,
    FIELD_MODEL_LOAD_MATERIAL_ANIM = 2,
    FIELD_MODEL_LOAD_MOTION = 4,
    FIELD_MODEL_LOAD_COLOR_ANIM = 8,
    FIELD_MODEL_LOAD_ONE_LIST_FIELD = 0x10,
    FIELD_MODEL_LOAD_ONE_LIST_CHARA = 0x20
};

typedef struct FieldModelInstance {
    Model model;
    char used;
    char pad231[0xF];
} FieldModelInstance;

typedef struct FieldModel {
    REF(FieldModelInstance) models;
    char name[32];
    char uvAnim[0x20];
    char pad44[0x4];
    REF(void) colorAnim;
    char pad4C[0x4];
    REF(void) motion;
    char pad54[0x4];
    char materialAnim[0xC];
    REF(void) motions;
    char pad68[0x8];
    PaletteAnim paletteAnim;
    int category;
    int modelCount;
    int flags;
} FieldModel;

#endif
