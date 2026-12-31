#ifndef GAME_UNIT_EVENTS_H
#define GAME_UNIT_EVENTS_H

#include "game/ref.h"
#include "game/stl.h"

struct BattleUnit;

struct UnitShotEvent {
    int frame;
    int id;
    int priority;
    int cond;
    int playsCamAnim;
};

struct UnitShakeEvent {
    int frame;
    int mode;
    int duration;
    float strengthX;
    float strengthY;
    int cond;
};

struct UnitShowEvent {
    int frame;
    unsigned char shows;
    int group;
    int cond;
};

struct UnitFreezeEvent {
    int frame;
    int freezeFrames;
    int cond;
};

struct UnitSlowEvent {
    int frame;
    int slowFrames;
    int slowRate;
    int cond;
};

struct UnitEffectEvent {
    int frame;
    int id;
    int target;
    int cond;
    int flags;
    int mode;
    int slot;
    float x;
    float y;
    float z;
    unsigned char kind;
};

struct UnitRollEvent {
    int frame;
    float roll;
    int frames;
    int cond;
};

struct UnitFovEvent {
    int frame;
    float fov;
    int frames;
    int cond;
};

struct UnitNearEvent {
    int frame;
    float distance;
    int cond;
};

struct UnitFarEvent {
    int frame;
    float distance;
    int cond;
};

struct UnitHandEvent {
    int frame;
    int hand;
    int pose;
    int cond;
};

struct UnitWeaponEvent {
    int frame;
    int weapon;
    int shows;
    int cond;
};

struct UnitFaceEvent {
    int frame;
    int face;
    int cond;
};

struct UnitBlinkEvent {
    int frame;
    int mode;
    int cond;
};

struct UnitDamageNumberEvent {
    int frame;
    int kind;
    int x;
    int y;
    int cond;
};

struct UnitFieldEvent {
    int frame;
    int slot;
    int cond;
};

struct UnitScreenFadeEvent {
    int frame;
    int from;
    int to;
    int length;
    int mode;
    int cond;
};

struct UnitHoldEvent {
    int frame;
    int value;
    int group;
    int cond;
};

struct UnitFieldFadeEvent {
    int frame;
    int mode;
    int unusedValue;
    int frames;
};

struct UnitFadeEvent {
    int frame;
    int frames;
    int fadesIn;
    int cond;
};

struct UnitActionVoiceEvent {
    int frame;
    int mode;
    int cond;
};

struct UnitMoveEvent {
    int frame;
    int mode;
    int kind;
    float x;
    float y;
    float z;
    int cond;
};

struct UnitZoomEvent {
    int frame;
    int mode;
    float amount;
    int frames;
    int cond;
};

struct UnitShiftEvent {
    int frame;
    int red;
    int green;
    int blue;
    int cond;
};

struct UnitBloomEvent {
    int frame;
    int first;
    int second;
    int third;
    int fourth;
    int cond;
};

struct UnitTextEvent {
    int frame;
    char text[0x60];
    int frames;
    int cond;
};

struct UnitPropShowEvent {
    int frame;
    unsigned char shows;
    int group;
    int cond;
};

struct PendingEntry {
    int frame;
    REF(BattleUnit) owner;
    int sounds[2];
    int bones[2];
    int effects[2];
    int extra;
    PendingEntry()
    {
        extra = -1;
        frame = -1;
        owner = 0;
        for (int i = 0; i < 2; ++i) {
            effects[i] = -1;
            bones[i] = -1;
            sounds[i] = -1;
        }
    }
};

struct UnitPatternCondition {
    int a, b, c, d, e, f, g, h;
    UnitPatternCondition() { a = b = c = d = e = f = g = h = 0; }
};

struct UnitPattern {
    int f0, f4, f8;
    int commands[6];
    int rates[6];
    UnitPatternCondition cond;
    int weight, priority;
    UnitPattern()
    {
        f0 = 0;
        f4 = f8 = 0;
        priority = 0;
        int i;
        for (i = 0, weight = 0; i < 6; i++) {
            commands[i] = 0;
            rates[i] = 0;
        }
    }
};

struct UnitEffectHandle {
    REF(struct Effect) effect;
    int flags;
    int sound;
    int bone;
    REF(BattleUnit) owner;

    UnitEffectHandle()
    {
        flags = 0;
        bone = -1;
        sound = -1;
    }
};

struct __attribute__((aligned(16))) UnitMessageVec {
    float x, y, z;
    UnitMessageVec() {}
    UnitMessageVec(const UnitMessageVec &o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnitMessage {
    int frame;
    int source, sound, bone, effect, addsEffect, action;
    UnitMessageVec position;
    unsigned char applies, mode;
};

typedef REF(struct BattleFile) BattleFilePtr;

#define UNIT_LIST(type, name) List<type> name

#include "game/battle_unit.h"

#endif
