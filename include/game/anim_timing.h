#ifndef GAME_ANIM_TIMING_H
#define GAME_ANIM_TIMING_H


enum AnimTimingFlag {
    ANIM_TIMING_RELOCATED = 1
};

typedef struct AnimTiming {
    float frameCount;
    float frameTime;
    int trackCount;
    void *tracks;
    unsigned int flags;
} AnimTiming;

#endif
