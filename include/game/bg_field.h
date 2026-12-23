#ifndef GAME_BG_FIELD_H
#define GAME_BG_FIELD_H

#include "game/vec.h"

typedef struct BgFieldPalette {
    void *f0;
    int f4;
} BgFieldPalette;

typedef struct BgField {
    int id;
    unsigned int flags;
    void *models;
    void *map;
    int f10;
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
    char light[4];
    int fA4;
    char padA8[0x8];
    Vec3 fB0;
    char padBC[0x4];
    Vec3 fC0;
    char padCC[0x4];
    int fD0;
    char padD4[0xC];
    char wave[4];
    char padE4[0x8];
    int dungeonAnimTime;
    int dungeonAnimStep;
    char padF4[0x10];
    Vec3 f104;
    BgFieldPalette palettes[5];
    void *partsBegin;
    void *partsEnd;
    char pad140[0x4];
    void *animPartsBegin;
    void *animPartsEnd;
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
    int f19C;
    char pad1A0[0x4];
    int dungeonLevel;
    int fieldLevel;
    int residentKind;
    char pad1B0[0x4];
    int trapEnterSub;
    int trapLeaveSub;
    void * scriptCode;
    char pad1C0[0x4];
} BgField;

#endif
