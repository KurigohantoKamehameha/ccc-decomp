#ifndef GAME_BATTLE_CAMERA_H
#define GAME_BATTLE_CAMERA_H

typedef struct BattleCameraKey {
    int unit;
    int part;
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
} BattleCameraKey;

typedef struct BattleCameraMove {
    BattleCameraKey from;
    BattleCameraKey to;
    int mode;
    int frames;
} BattleCameraMove;

typedef struct BattleCameraView {
    float minDist;
    float maxDist;
    float y;
    float angles[3];
    float roll;
    float tilt;
    char pad20[0x20];
    int f40;
    int f44;
    char pad48[0x8];
} BattleCameraView;

typedef struct BattleCameraShot {
    int side;
    int f4;
    int kind;
    int fC;
    int f10;
    float f14;
    int f18[4];
    int f28;
    int f2C;
    int f30;
    int f34;
    int mode;
    float f3C;
    int f40;
    int f44;
    int f48;
    float f4C;
    int f50;
} BattleCameraShot;

typedef struct BattleCameraData {
    float minDist;
    float maxDist;
    float y;
    char padC[0x4];
    float f10;
    char pad14[0x8];
    float f1C;
    char pad20[0x8];
    float angles[3];
    float roll;
    float tilt;
    BattleCameraMove moves[6][3];
    BattleCameraKey keys[3];
    BattleCameraView f6E4;
    BattleCameraView f734;
    BattleCameraKey f784;
    BattleCameraMove f7AC[3];
    BattleCameraShot shots[1];
} BattleCameraData;

#endif
