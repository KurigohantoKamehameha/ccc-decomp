#ifndef GAME_ACTOR_H
#define GAME_ACTOR_H

#include "game/vec.h"
#include "game/script_state.h"
#include "game/actor_motion.h"

typedef struct ActorLink {
    struct Actor *actor;
    struct ActorLink *next, *prev;
} ActorLink;

typedef struct ActorModel {
    unsigned int flags;
    char pad4[0x5];
    unsigned char f9;
    char padA[0x6];
    Vec3WA position;
    Vec3WA rotation;
    char pad30[0x10];
    Mat4 matrix;
    void *motion;
    char pad84[0x88];
    float frame;
    float f110;
    char pad114[0x10];
    float blend;
    char pad128[0x1C];
    unsigned char alpha;
    char pad145[0x7B];
    unsigned char f1C0;
    char pad1C1[0x1F];
    int color;
    void *rotations;
    int f1E8;
    void *shapeMotion;
    int f1F0;
    char pad1F4[0x3C];
} ActorModel;

typedef union ActorColor {
    struct {
        unsigned char r, g, b, a;
    } c;
    int v;
} ActorColor;

typedef struct ActorFade {
    int state;
    ActorColor from, to, cur;
    int time, length;
} ActorFade;

typedef struct ActorTextures {
    int f0;
    int count;
    void *textures;
    int fC;
    int current;
    int f14;
    int f18;
    void *f1C;
} ActorTextures;

typedef struct ActorSlot {
    int w[0x108];
} ActorSlot;

typedef struct ActorEffect {
    int f0, f4, f8;
} ActorEffect;

typedef struct ActorSettings {
    unsigned int flags;
    float f4;
    float f8;
    float fC;
    float radius;
    float width;
    int f18;
    int f1C;
    int f20;
    int f24;
} ActorSettings;

typedef struct Actor {
    int f0;
    int f4;
    int f8;
    int kind;
    int f10;
    int id;
    int group;
    unsigned int flags;
    int f20;
    int linkId;
    int f28;
    int action;
    int currentAction;
    int primaryAction;
    int secondaryAction;
    int options;
    unsigned int stateFlags;
    unsigned int reactions;
    int f48;
    int f4C;
    float speed;
    float f54;
    float f58;
    float f5C;
    float maxTurn;
    int hidden;
    int nextHidden;
    int f6C;
    int f70;
    int f74;
    int f78;
    int f7C;
    int f80;
    int f84;
    int f88[16];
    int fC8;
    int fCC;
    int fD0;
    int blinkTime;
    int firstLock;
    int secondLock;
    int fE0;
    int fE4;
    ActorFade fade;
    Script script;
    Vec4A right;
    Vec4A up;
    Vec4A forward;
    Vec3 pos;
    char pad21C[0x18];
    float f234;
    char pad238[0x8];
    int buttons[5];
    float stickX;
    float stickY;
    char pad25C[0x4];
    Script script2;
    int f340;
    int aiFlags;
    char pad348[0x8];
    Vec3A spawnPos;
    char pad360[0x10];
    Vec3WA pathGoal;
    Vec3A f380;
    char pad390[0x10];
    int pathId;
    int pathFrom;
    int pathTo;
    char pad3AC[0x8];
    int f3B4;
    int f3B8;
    int f3BC;
    int f3C0;
    int f3C4;
    int f3C8;
    unsigned int f3CC;
    int f3D0;
    int f3D4;
    char pad3D8[0x8];
    int f3E0;
    int f3E4;
    int f3E8;
    int f3EC;
    ActorModel resource;
    char rotations[0x10];
    ActorMotion motion;
    char pad8BC[0x4];
    char f8C0[12];
    void *f8CC;
    char f8D0[12];
    void *model;
    void *f8E0;
    void *attachment;
    void *textures;
    int hiShape;
    int hiAgain;
    int hiMode;
    int hiStep;
    int hiWait;
    int f900;
    void *partFades;
    int partFadeCount;
    void *effect;
    ActorLink node;
    ActorLink link;
    void *owner;
    void *f92C;
    struct Actor *leader;
    struct Actor *partner;
    int *actions;
    int f93C;
    void *rules;
    void *altRules;
    ActorSettings *settings;
    void *f94C;
    int f950;
    int f954;
    int f958;
    int groundAttr;
    int onGround;
    char pad964[0xC];
    Vec3A groundNormal;
    int followFlags;
    int followPath;
    int followIndex;
    float followSpeed;
    char name[0x10];
    int file;
    ActorTextures f9A4;
    ActorTextures f9C4;
    void *f9E4;
    ActorTextures f9E8;
    int fA08;
    int fA0C;
    int fA10;
    int fA14;
    unsigned char fA18;
    char padA19[0x7];
    Vec3WA position;
    Vec3WA rot;
    Vec3WA prevPosition;
    Vec3WA prevRot;
    Vec3WA scale;
    Vec3WA velocity;
    unsigned int fA80;
    float turnSpeed;
    float turnYaw;
    char padA8C[0x4];
    float fA90;
    char padA94[0x8];
    int fA9C;
    int variant;
    char padAA4[0xC];
    Vec3WA goal;
    char padAC0[0x10];
    unsigned char moving;
    char padAD1[3];
    float moveTime;
    char padAD8[0x8];
    ActorSlot slots[4];
    int tintMode;
    int tintFrom;
    int tintTo;
    int tintTime;
    int tintLength;
    int f1B74;
    int f1B78;
    int f1B7C;
    int f1B80;
    int f1B84;
    int f1B88;
    void *data;
    int charaId;
    short *f1B94;
    unsigned char f1B98;
    char pad1B99[0x3];
    int timer;
    struct Actor *targetActor;
    int f1BA4;
    int overlayState;
    int overlayMode;
    int overlayFrom;
    int overlayTo;
    float overlayTime;
    float overlayLength;
    int fx;
    int f1BC4;
    int f1BC8;
    int f1BCC;
    int f1BD0;
    float drawDistance;
    float f1BD8;
    float speedScale;
    unsigned short cooldown;
    unsigned char async;
    char pad1BE3[0x1];
    ActorEffect *effects[8];
    void *vtable;
    char pad1C08[0x8];
} Actor;


#endif
