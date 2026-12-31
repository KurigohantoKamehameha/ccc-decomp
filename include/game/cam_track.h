#ifndef GAME_CAM_TRACK_H
#define GAME_CAM_TRACK_H

#include "game/ref.h"


// With angles the camera is aimed by rotation, otherwise by a target point.
enum CamAnimFlag {
    CAM_ANIM_RELOCATED = 1,
    CAM_ANIM_HAS_ANGLES = 2
};

typedef struct CamKey {
    int time;
    float value;
} CamKey;

typedef struct CamTrack {
    int end;
    int count;
    REF(CamKey) keys;
} CamTrack;

typedef struct CamAnim {
    CamTrack position[3];
    CamTrack look[3];
    CamTrack rotation[3];
    CamTrack fov;
    CamTrack roll;
    int length;
    int flags;
} CamAnim;

typedef struct CamBankEntry {
    REF(void) anim;
    int id;
} CamBankEntry;

#endif
