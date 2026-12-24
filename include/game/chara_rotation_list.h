#ifndef GAME_CHARA_ROTATION_LIST_H
#define GAME_CHARA_ROTATION_LIST_H

typedef struct CharaRotation {
    int id;
    float x, y, z;
    float speed;
    float angle;
} CharaRotation;

typedef struct CharaRotationList {
    void *vtable;
    CharaRotation *entries;
    int count;
    unsigned char active;
} CharaRotationList;

#endif
