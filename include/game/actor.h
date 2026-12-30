#ifndef GAME_ACTOR_H
#define GAME_ACTOR_H

#include "game/bool.h"
#include "game/vec.h"
#include "game/script_state.h"
#include "game/actor_flags.h"
#include "game/actor_ai_params.h"
#include "game/actor_motion.h"
#include "game/actor_rule.h"
#include "game/actor_callback.h"
#include "game/chara_anim_paks.h"
#include "game/look_pose.h"
#include "game/model.h"
#include "game/motion_set.h"
#include "game/palette_anim.h"

struct CostumePalettes;

typedef struct ActorLink {
    struct Actor *actor;
    struct ActorLink *next, *prev;
} ActorLink;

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
    int id;
    int count;
    void *textures;
    int fC;
    int current;
    int part1;
    int part2;
    void *mode;
} ActorTextures;

typedef struct ActorEffect {
    int data, list, pack;
} ActorEffect;

enum ActorSettingFlag {
    ACTOR_SETTING_MOTION_PAK = 0x1,
    ACTOR_SETTING_OBJECT_SCRIPT = 0x2,
    ACTOR_SETTING_UV_ANIM = 0x4,
    ACTOR_SETTING_TEXTURE_SET = 0x10,
    ACTOR_SETTING_EFFECT_PACK = 0x20,
    ACTOR_SETTING_SECOND_MOTION_PAK = 0x80,
    ACTOR_SETTING_ANIM_PAK = 0x100,
    ACTOR_SETTING_EYE_TEXTURES = 0x200,
    ACTOR_SETTING_MOUTH_TEXTURES = 0x400,
    ACTOR_SETTING_COSTUME_TEXTURES = 0x800,
    ACTOR_SETTING_COSTUME_TEXTURES_ALT = 0x1000,
    ACTOR_SETTING_DUNGEON_ICON = 0x2000,
    ACTOR_SETTING_BLINK_BONE = 0x4000,
    ACTOR_SETTING_BLINK_SHAPE = 0x10000
};

typedef struct ActorSettings {
    unsigned int flags;
    float pushWeight;
    float modelScale;
    float scale;
    float radius;
    float width;
    int hasHands;
    int f1C;
    int blobShadow;
    int baseModel;
} ActorSettings;

typedef struct Actor {
    int f0;
    int f4;
    int f8;
    int kind;
    int scriptSlot;
    int id;
    int group;
    unsigned int flags;
    int assetFlags;
    int linkId;
    int motionMode;
    int action;
    int currentAction;
    int primaryAction;
    int secondaryAction;
    int options;
    unsigned int stateFlags;
    unsigned int reactions;
    int actionFlags;
    int aiEvents;
    float speed;
    float f54;
    float acceleration;
    float f5C;
    float maxTurn;
    int hidden;
    int nextHidden;
    int f6C;
    int fadeStep;
    int respawnTime;
    int respawnEvent;
    int frameCounter;
    int f80;
    int serial;
    int hitIds[16];
    int hitIdCount;
    int fCC;
    int fD0;
    int blinkTime;
    int firstLock;
    int secondLock;
    int reappearDelay;
    int safeTime;
    ActorFade fade;
    Script script;
    Vec4A right;
    Vec4A up;
    Vec4A forward;
    Vec3 pos;
    char pad21C[0x4];
    Vec3WA returnPos;
    float returnPitch;
    float returnYaw;
    float returnRoll;
    char pad23C[0x4];
    int buttons[5];
    float stickX;
    float stickY;
    char pad25C[0x4];
    Script script2;
    int aiGoal;
    int aiFlags;
    int aiState;
    int aiSubState;
    Vec3WA spawnPos;
    float homeRange;
    char pad364[0xC];
    Vec3WA pathGoal;
    Vec3WA aiPos;
    Vec3WA aiSavedPos;
    int pathId;
    int pathFrom;
    int pathTo;
    int patrolPoint;
    float arriveDistance;
    int dashTimer;
    int pauseTimer;
    int pauseTime;
    int aiCycleWait;
    int aiCycleActive;
    int f3C8;
    unsigned int autoBattleTimer;
    int aiTimer;
    int aiRandomTimer;
    char pad3D8[0x8];
    int autoWinCount;
    int treasureCount;
    int pendingTrigger;
    int aiEventId;
    Model model;
    char rotations[0x10];
    ActorMotion motion;
    ActorCallback materialAnimCallback;
    LookPose *lookPose;
    CharaAnimPaks animPaks;
    MotionSet *motionSet;
    void *textureSet;
    void *attachment;
    void *textures;
    int hiShape;
    int hiAgain;
    int hiMode;
    int hiStep;
    int hiWait;
    int blinkApplied;
    void *partFades;
    int partFadeCount;
    void *effect;
    ActorLink node;
    ActorLink link;
    void *owner;
    struct Actor *nearestTarget;
    struct Actor *leader;
    struct Actor *partner;
    int *actions;
    int aiStates;
    ActorRule *rules;
    ActorRule *altRules;
    ActorSettings *settings;
    ActorAiParams *aiParams;
    int floorScript;
    int aiScript;
    int footprintDelay;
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
    ActorTextures eyeTextures;
    ActorTextures mouthTextures;
    struct CostumePalettes *costumePack;
    ActorTextures costumeTextures;
    int glassColorId;
    int legColorId;
    int accessoryFlags;
    int accessoryArg;
    unsigned char hiShapeShown;
    char padA19[0x7];
    Vec3WA position;
    Vec3WA rot;
    Vec3WA prevPosition;
    Vec3WA prevRot;
    Vec3WA scale;
    Vec3WA velocity;
    unsigned int moveFlags;
    float turnSpeed;
    float turnYaw;
    char padA8C[0x4];
    float footRestHeight;
    char padA94[0x8];
    int modelVariant;
    int variant;
    char padAA4[0xC];
    Vec3WA goal;
    char padAC0[0x10];
    unsigned char moving;
    char padAD1[3];
    float moveTime;
    char padAD8[0x8];
    PaletteAnim paletteAnims[4];
    int tintMode;
    int tintFrom;
    int tintTo;
    int tintTime;
    int tintLength;
    int usedItemCategory;
    int usedItemId;
    int fieldEffectId;
    int fieldEffectGroup;
    int usedSkill;
    int skillCost;
    void *data;
    int charaId;
    short *skillTable;
    unsigned char freeSkills;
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
    struct Effect *fx;
    int battleEnemyId;
    int scriptMarker;
    int scriptEntry;
    int scriptMotion;
    float drawDistance;
    float baseSpeedScale;
    float speedScale;
    unsigned short cooldown;
    bool async;
    char pad1BE3[0x1];
    ActorEffect *effects[8];
    void *vtable;
    char pad1C08[0x8];
} Actor;


#endif
