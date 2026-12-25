#ifndef GAME_BATTLE_CAMERA_H
#define GAME_BATTLE_CAMERA_H

typedef struct BattleCameraKey {
    int unit;
    int part;
    float pitch;
    float yaw;
    float dist;
    float roll;
    float offsetX;
    float offsetY;
    float offsetZ;
    float cameraRoll;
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
    int freezeFrames;
    int endDelay;
    char pad48[0x8];
} BattleCameraView;

typedef struct BattleCameraShot {
    int side;
    int part;
    int kind;
    float pitch;
    float yaw;
    float dist;
    float roll;
    float offsetX;
    float offsetY;
    float offsetZ;
    int freezeFrames;
    int delay;
    int frames;
    int dollyStart;
    int mode;
    float endDist;
    int dollyFrames;
    int orbitStart;
    int f48;
    float orbitAngle;
    int orbitFrames;
} BattleCameraShot;

typedef struct BattleCameraData {
    float minDist;
    float maxDist;
    float y;
    char padC[0x4];
    float viewAngle1;
    char pad14[0x8];
    float viewAngle2;
    char pad20[0x8];
    float angles[3];
    float roll;
    float tilt;
    BattleCameraMove moves[6][3];
    BattleCameraKey keys[3];
    BattleCameraView evenView;
    BattleCameraView finishView;
    BattleCameraKey battleKey;
    BattleCameraMove endMoves[3];
    BattleCameraShot shots[1];
} BattleCameraData;

#endif
