#ifndef GAME_MOB_ANIM_H
#define GAME_MOB_ANIM_H

#include "game/ref.h"

// Without it the tracks hold MobKeyShort keys.
enum MobAnimFlag {
    MOB_ANIM_FULL_KEYS = 2
};

typedef struct MobKeyShort {
    int time;
    char pad4[0x24];
} MobKeyShort;

typedef struct MobAnimTrack {
    int keyCount;
    REF(void) keys;
} MobAnimTrack;

typedef struct MobAnim {
    short flags;
    short pad2;
    int trackCount;
    int length;
    REF(MobAnimTrack) tracks;
} MobAnim;

typedef struct MobAnimEntry {
    int id;
    REF(MobAnim) anim;
} MobAnimEntry;

typedef struct MobAnimPack {
    REF(void) p0;
    int id;
    int count;
    REF(MobAnimEntry) items;
} MobAnimPack;

#endif
