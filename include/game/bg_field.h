#ifndef GAME_BG_FIELD_H
#define GAME_BG_FIELD_H

#include "game/ref.h"
#include "game/model.h"
#include "game/vec.h"

enum BgFieldFlag {
    BG_FIELD_HAS_MAP = 1,
    BG_FIELD_HIDDEN = 2,
    BG_FIELD_TRAPS_ENABLED = 4
};

enum BgPartFlag {
    BG_PART_HIDDEN = 0x2000,
    BG_PART_REMOVED = 0x10000,
    BG_PART_POISON_TRAP = 0x1000000,
    BG_PART_STUN_TRAP = 0x2000000,
    BG_PART_ZONE_TRAP = 0x4000000
};

enum BgResidentKind {
    BG_RESIDENT_DUNGEON = 1,
    BG_RESIDENT_SCHOOL
};

struct BgFieldModel;
struct DungeonMap;
struct FieldModel;
struct PartCollision;

typedef struct BgFieldPalette {
    REF(void) entries;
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
    REF(struct BgFieldModel) models;
    REF(struct DungeonMap) map;
    REF(struct PartCollision) partCollisions;
    REF(void) collision;
    REF(void) shadowCollision;
    REF(int) shadowSeen;
    char collisionList[0x60];
    REF(void) design;
    REF(void) navigation;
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
    REF(void) mainModels;
    REF(void) mainModelsEnd;
    char pad140[0x4];
    REF(void) frontModels;
    REF(void) frontModelsEnd;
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
    unsigned char colorFadeActive;
    char pad199[0x3];
    int baseAmbient;
    int modelCount;
    int dungeonLevel;
    int fieldLevel;
    int residentKind;
    char pad1B0[0x4];
    int trapEnterSub;
    int trapLeaveSub;
    REF(void) scriptCode;
    char pakPath[0x40];
} BgField;

typedef struct BgPartEntry {
    REF(struct FieldModel) model;
    int index;
    unsigned int flags;
    float alpha;
    float rotationY;
    char pad14[0xC];
    Vec3 position;
    int f2C;
} BgPartEntry;

typedef struct BgAnimPartEntry {
    REF(struct FieldModel) model;
    int index;
    unsigned int flags;
    float alpha;
    float rotationY;
    char pad14[0xC];
    Vec3 position;
    int f2C;
    Model modelData;
} BgAnimPartEntry;

#endif
