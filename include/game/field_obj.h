#ifndef GAME_FIELD_OBJ_H
#define GAME_FIELD_OBJ_H

#include "game/vec.h"

typedef struct FieldObj {
    int f0;
    int speed;
    int f8;
    float fC;
    char pad10[0x34];
    void *scriptBase;
    char pad48[0x4];
    void * vars;
    char pad50[0x4];
    int state;
    char pad58[0x20];
    int subScriptCount;
    void *subScripts;
    char pad80[0x54];
    void *owner;
    char padD8[0x4];
    void * follow;
    int kind;
    int scriptId;
    int id;
    unsigned int flags;
    unsigned int drawFlags;
    int markerId;
    int serial;
    int hitKind;
    char pad100[0xC];
    int effectKind;
    int effectAmount;
    char pad114[0x8];
    int effectParam;
    char name[32];
    char name2[32];
    int attachActorId;
    int attachBone;
    void *model;
    char pad16C[0x4];
    Vec3WA position;
    Vec3WA scale;
    Vec3WA rotation;
    void *shape;
    float radius;
    float drawDistance;
    float alpha;
    float alphaFrom;
    float alphaTo;
    int actor;
    char pad1BC[0x4];
    Vec3WA moveTarget;
    int fadeFrame;
    int fadeFrames;
    unsigned int savedDrawFlags;
    int collisionData;
    void *collision;
    int colorFrom;
    int colorTo;
    int colorTime;
    int colorDuration;
    int originalColor;
    char pad1F8[0x8];
    int moveTime;
    int moveDuration;
    char pad208[0x8];
    Vec3WA moveFrom;
    Vec3WA moveTo;
    void *listNext;
    char pad234[0x1EC];
} FieldObj;

#endif
