#ifndef GAME_BATTLE_EVENTS_H
#define GAME_BATTLE_EVENTS_H

#include "game/stl.h"

struct BattleObject {
    char pad00[0x90];
    short flags;
    char pad92[0xDC - 0x92];
    int (*callback)(void *);
    int drawCallback, updateArg, drawArg;
    int bone;
    int target;
    unsigned short fF4, callbackFlags;
    char padF8[0x108 - 0xF8];
    float x, y, z;

    void SetFlag10(bool on) {
        flags = (flags & ~0x400) | ((on & 1) << 10);
    }
};

struct EventState;

struct BattleEvent {
    BattleObject *object;
    int flags;
    int soundHandle, bone;
    EventState *owner;

    BattleEvent() {
        flags = 0;
        bone = -1;
        soundHandle = -1;
    }
};

struct EventState {
    int id;
    char pad04[0xC];
    void *secondary;
    int side;
    int unitKind;
    char pad1C[0x50 - 0x1C];
    int kind;
    char pad54[0x11E4 - 0x54];
    unsigned char active;
    char pad11E5[0x1248 - 0x11E5];
    unsigned char secondaryActive;
    char pad1249[0x1300 - 0x1249];
    char effect[0x137C - 0x1300];
    List<BattleEvent> events;
};

extern "C" int EffectSystem_IsAlive(BattleObject *);

#endif
