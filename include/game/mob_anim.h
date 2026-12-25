#ifndef GAME_MOB_ANIM_H
#define GAME_MOB_ANIM_H

typedef struct MobKeyShort {
    int time;
    char pad4[0x24];
} MobKeyShort;

typedef struct MobAnimTrack {
    int keyCount;
    void *keys;
} MobAnimTrack;

typedef struct MobAnim {
    short flags;
    short pad2;
    int trackCount;
    int length;
    MobAnimTrack *tracks;
} MobAnim;

typedef struct MobAnimEntry {
    int id;
    MobAnim *anim;
} MobAnimEntry;

typedef struct MobAnimPack {
    void *p0;
    int id;
    int count;
    MobAnimEntry *items;
} MobAnimPack;

#endif
