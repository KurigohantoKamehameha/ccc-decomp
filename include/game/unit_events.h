#ifndef GAME_UNIT_EVENTS_H
#define GAME_UNIT_EVENTS_H

#include "game/stl.h"

struct BattleUnit;

struct UnitCameraEvent {
    int frame;
    int a;
    int b;
    int c;
    int cond;
};

struct UnitEvent11DC {
    int frame;
    int a;
    int b;
    float x;
    float y;
    int cond;
};

struct UnitEvent11E0 {
    int frame;
    unsigned char a;
    int b;
    int cond;
};

struct UnitEvent11E8 {
    int frame;
    int b;
    int cond;
};

struct UnitEvent11EC {
    int frame;
    int a;
    int b;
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

struct UnitEvent11F4 {
    int frame;
    float f;
    int b;
    int cond;
};

struct UnitEvent11F8 {
    int frame;
    float f;
    int b;
    int cond;
};

struct UnitEvent11FC {
    int frame;
    float f;
    int cond;
};

struct UnitEvent1200 {
    int frame;
    float f;
    int cond;
};

struct UnitHandEvent {
    int frame;
    int a;
    int b;
    int cond;
};

struct UnitWeaponEvent {
    int frame;
    int a;
    int b;
    int cond;
};

struct UnitEvent120C {
    int frame;
    int b;
    int cond;
};

struct UnitEvent1210 {
    int frame;
    int b;
    int cond;
};

struct UnitEvent1214 {
    int frame;
    int a;
    int b;
    int c;
    int cond;
};

struct UnitEvent1218 {
    int frame;
    int b;
    int cond;
};

struct UnitEvent121C {
    int frame;
    int a;
    int b;
    int c;
    int d;
    int cond;
};

struct UnitEvent1220 {
    int frame;
    int a;
    int b;
    int cond;
};

struct UnitEvent1224 {
    int frame;
    int a;
    int b;
    int c;
};

struct UnitEvent1228 {
    int frame;
    int a;
    int b;
    int cond;
};

struct UnitEvent122C {
    int frame;
    int b;
    int cond;
};

struct UnitMoveEvent {
    int frame;
    int a;
    int b;
    float x;
    float y;
    float z;
    int cond;
};

struct UnitEvent1234 {
    int frame;
    int a;
    float f;
    int c;
    int cond;
};

struct UnitEvent1238 {
    int frame;
    int a;
    int b;
    int c;
    int cond;
};

struct UnitEvent123C {
    int frame;
    int a;
    int b;
    int c;
    int d;
    int cond;
};

struct UnitTextEvent {
    int frame;
    char text[0x60];
    int value;
    int cond;
};

struct UnitEvent1244 {
    int frame;
    unsigned char a;
    int b;
    int cond;
};

struct PendingEntry {
    int id;
    BattleUnit *owner;
    int first[2];
    int second[2];
    int third[2];
    int extra;
    PendingEntry()
    {
        extra = -1;
        id = -1;
        owner = 0;
        for (int i = 0; i < 2; ++i) {
            third[i] = -1;
            second[i] = -1;
            first[i] = -1;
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
    struct Effect *effect;
    int flags;
    int sound;
    int bone;
    BattleUnit *owner;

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

typedef struct BattleFile *BattleFilePtr;

#define UNIT_LIST(type, name) List<type> name

#include "game/battle_unit.h"

#endif
