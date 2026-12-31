#ifndef GAME_FIELD_OBJ_H
#define GAME_FIELD_OBJ_H

#include "game/ref.h"
#include "game/dlist.h"
#include "game/script_state.h"
#include "game/vec.h"

// USED: a switch that is on, an open door, a taken treasure.
// FACES_CAMERA copies the whole camera rotation, TURNS_TO_CAMERA only its yaw.
enum FieldObjFlag {
    FIELD_OBJ_UNLISTED = 2,
    FIELD_OBJ_NO_COLLISION = 8,
    FIELD_OBJ_NEEDS_ACTIVE_FIELD = 0x10,
    FIELD_OBJ_USED = 0x20,
    FIELD_OBJ_TRIGGER = 0x40,
    FIELD_OBJ_TRIGGERED = 0x80,
    FIELD_OBJ_HITS = 0x100,
    FIELD_OBJ_HAS_HIT = 0x200,
    FIELD_OBJ_TOUCHED_BY_PLAYER = 0x400,
    FIELD_OBJ_TOUCHED_BY_ENEMY = 0x800,
    FIELD_OBJ_TREASURE = 0x1000,
    FIELD_OBJ_FACES_CAMERA = 0x2000,
    FIELD_OBJ_TURNS_TO_CAMERA = 0x4000,
    FIELD_OBJ_UPDATED_LATE = 0x8000,
    FIELD_OBJ_DISABLED = 0x10000,
    FIELD_OBJ_OPENED = 0x40000,
    FIELD_OBJ_STOPS_WHEN_PAUSED = 0x100000,
    FIELD_OBJ_REMOVED = 0x200000,
    FIELD_OBJ_HITS_PLAYER_ONLY = 0x400000,
    FIELD_OBJ_HITS_UNTARGETABLE = 0x4000000,
    FIELD_OBJ_SPAWNED_BY_ACTOR = 0x20000000,
    FIELD_OBJ_WORKS_IN_EVENTS = 0x80000000
};

enum FieldObjDrawFlag {
    FIELD_OBJ_HIDDEN = 1,
    FIELD_OBJ_DRAWN_FIRST = 4,
    FIELD_OBJ_DRAWN_LAST = 8
};

struct Actor;
struct Collision;
struct Model;

typedef struct FieldObj {
    int f0;
    int speed;
    int f8;
    float fC;
    REF(int) drawCode;
    REF(int) frameCode;
    char pad18[0x2C];
    REF(char) scriptBase;
    int varCount;
    REF(REF(struct Model)) vars;
    char pad50[0x4];
    int state;
    char pad58[0x20];
    int subScriptCount;
    REF(struct Script) subScripts;
    char pad80[0x54];
    REF(struct FieldObj) owner;
    char padD8[0x4];
    REF(void) follow;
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
    REF(struct Model) model;
    char pad16C[0x4];
    Vec3WA position;
    Vec3WA scale;
    Vec3WA rotation;
    REF(void) shape;
    float radius;
    float drawDistance;
    float alpha;
    float alphaFrom;
    float alphaTo;
    REF(struct Actor) actor;
    char pad1BC[0x4];
    Vec3WA moveTarget;
    int fadeFrame;
    int fadeFrames;
    unsigned int savedDrawFlags;
    REF(void) collisionData;
    REF(struct Collision) collision;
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
