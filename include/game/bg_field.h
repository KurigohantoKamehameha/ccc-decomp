#ifndef GAME_BG_FIELD_H
#define GAME_BG_FIELD_H

#include "game/vec.h"

typedef struct BgFieldPalette {
    void *entries;
    int count;
} BgFieldPalette;

typedef struct BgLight {
    int lightBox;
    int enabled;
    char pad8[0x8];
    Vec3WA direction;
    Vec3WA position;
    int shadowColor;
    char pad34[0xC];
} BgLight;

typedef struct BgField {
    int id;
    unsigned int flags;
    void *models;
    void *map;
    int partCollisions;
    void *collision;
    void *shadowCollision;
    int *shadowSeen;
    char collisionList[0x60];
    void *design;
    void *navigation;
    int fogEnabled;
    unsigned int fogColor;
    float fogNear;
    float fogFar;
    char pad98[0x8];
    BgLight light;
    char wave[4];
    char padE4[0x8];
    int dungeonAnimTime;
    int dungeonAnimStep;
    char padF4[0x10];
    Vec3 poisonRate;
    BgFieldPalette palettes[5];
    void *mainModels;
    void *mainModelsEnd;
    char pad140[0x4];
    void *frontModels;
    void *frontModelsEnd;
    char pad14C[0x4];
    int partList;
    int partListEnd;
    char pad158[0x4];
    int animPartList;
    int animPartListEnd;
    char pad164[0x10];
    int paletteFrom;
    int paletteTo;
    int paletteTime;
    int paletteDuration;
    unsigned char paletteFadeActive;
    char pad185[0x3];
    int colorFrom;
    int colorTo;
    int colorTime;
    int colorDuration;
    char pad198[0x4];
    int baseAmbient;
    int modelCount;
    int dungeonLevel;
    int fieldLevel;
    int residentKind;
    char pad1B0[0x4];
    int trapEnterSub;
    int trapLeaveSub;
    void * scriptCode;
    char pad1C0[0x4];
} BgField;

typedef struct BgPartEntry {
    struct FieldModel *model;
    int f4;
    unsigned int flags;
    float alpha;
    float rotationY;
    char pad14[0xC];
    Vec3 position;
    int f2C;
} BgPartEntry;

#endif
