#ifndef GAME_CAMERA_PARAMS_H
#define GAME_CAMERA_PARAMS_H

typedef struct CameraParams {
    float fieldDistance;
    float fieldEyeHeight;
    float fieldTargetHeight;
    float fieldTurnSpeed;
    float fieldFov;
    float dungeonDistance;
    float dungeonEyeHeight;
    float dungeonTargetHeight;
    float dungeonTurnSpeed;
    float dungeonFov;
    int pad28;
    struct {
        int a;
        int b;
    } resultDigits[8];
} CameraParams;

#endif
