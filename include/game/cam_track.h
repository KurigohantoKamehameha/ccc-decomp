#ifndef GAME_CAM_TRACK_H
#define GAME_CAM_TRACK_H


typedef struct CamKey {
    int time;
    float value;
} CamKey;

typedef struct CamTrack {
    int end;
    int count;
    CamKey *keys;
} CamTrack;

typedef struct CamBankEntry {
    void *anim;
    int id;
} CamBankEntry;

#endif
