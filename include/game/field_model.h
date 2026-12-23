#ifndef GAME_FIELD_MODEL_H
#define GAME_FIELD_MODEL_H

#include "game/vec.h"

typedef struct FieldModel {
    void *models;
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
    char paletteAnim[0x41C];
    char pad48C[0x4];
    int category;
    int modelCount;
    int flags;
} FieldModel;

#endif
