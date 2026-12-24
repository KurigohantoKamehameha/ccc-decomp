#ifndef GAME_MOB_ANIM_H
#define GAME_MOB_ANIM_H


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

#endif
