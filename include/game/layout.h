#ifndef GAME_LAYOUT_H
#define GAME_LAYOUT_H

typedef struct Mob Mob;

typedef struct Layout {
    Mob *mob;
    unsigned int flags;
    int motion;
    int fC;
    int f10;
    int f14;
    int motionFrames;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    float f30;
    float f34;
    char pad38[0x8];
    float x;
    float y;
    char pad48[0x8];
    unsigned char visible;
    char pad51[0xF];
} Layout;

Layout *Layout_Init(Layout *l);
void Layout_PlayMotion(Layout *l, int motion, unsigned char restart, unsigned char loop);
void Layout_SetFlags(Layout *l, unsigned int flags);
void Layout_ClearFlags(Layout *l, unsigned int flags);

#endif
