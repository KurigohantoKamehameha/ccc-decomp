#ifndef GAME_FIELD_OBJ_H
#define GAME_FIELD_OBJ_H

#include "game/dlist.h"
#include "game/script_state.h"
#include "game/vec.h"

struct Actor;
struct Collision;
struct Model;

typedef struct FieldObj {
    int f0;
    int speed;
    int f8;
    float fC;
    int *drawCode;
    int *frameCode;
    char pad18[0x2C];
    char *scriptBase;
    int varCount;
    struct Model **vars;
    char pad50[0x4];
    int state;
    char pad58[0x20];
    int subScriptCount;
    struct Script *subScripts;
    char pad80[0x54];
    struct FieldObj *owner;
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
    int hitParams[3];
    int effectKind;
    int effectAmount;
    int effectOptions[2];
    int effectParam;
    char name[32];
    char name2[32];
    int attachActorId;
    int attachBone;
    struct Model *model;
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
    struct Actor *actor;
    char pad1BC[0x4];
    Vec3WA moveTarget;
    int fadeFrame;
    int fadeFrames;
    unsigned int savedDrawFlags;
    void *collisionData;
    struct Collision *collision;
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
    DListNode node;
} FieldObj;

#endif
