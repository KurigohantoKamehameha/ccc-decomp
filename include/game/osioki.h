#ifndef GAME_OSIOKI_H
#define GAME_OSIOKI_H

#include "game/ref.h"
#include "game/layout.h"
#include "game/mob_part.h"
#include "game/state_prop.h"
#include "game/file_ref.h"

typedef struct OsiokiHeart {
    MobPart part;
    unsigned char used;
    unsigned char done;
    char pad1E2[0xE];
} OsiokiHeart;

typedef struct OsiokiParams {
    int cursor;
    int cursorState;
    unsigned char ready;
    unsigned char f9;
#ifdef __cplusplus
    OsiokiParams() {}
    OsiokiParams(const OsiokiParams &o) { cursor = o.cursor; cursorState = o.cursorState; ready = o.ready; f9 = o.f9; }
#endif
} OsiokiParams;

typedef struct Osioki {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout startLayout;
    Layout selectLayout;
    Layout cursorLayout;
    Layout filterLayout;
    Layout charaLayout;
    Layout sgLayout;
    Layout hpLayout;
    FileRef text;
    ScreenState state;
    OsiokiParams params;
    int mode;
    int modeStep;
    int charaId;
    int f328;
    int f32C;
    Vec2WA offset;
    int f340;
    int hpAnim;
    int hp;
    int damage;
    OsiokiHeart hearts[3];
    REF(void) effectPack;
    int firstEffect;
    int secondEffect;
    REF(void) effect;
    unsigned char openedEffects;
    char pad931[0xF];
} Osioki;

#endif
