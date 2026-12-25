#ifndef GAME_ANIM_ARC_H
#define GAME_ANIM_ARC_H

typedef struct AnimArcHeader {
    int f0;
    int count;
    int w[6];
} AnimArcHeader;

typedef struct AnimArcEntry {
    int len;
    int w[31];
} AnimArcEntry;

#endif
