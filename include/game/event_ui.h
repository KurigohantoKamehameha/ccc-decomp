#ifndef GAME_EVENT_UI_H
#define GAME_EVENT_UI_H

#include "game/layout.h"
#include "game/state_prop.h"

typedef struct EventUIParams {
    unsigned char f0;
    unsigned char f1;
#ifdef __cplusplus
    EventUIParams() {}
    EventUIParams(const EventUIParams &o) { f0 = o.f0; f1 = o.f1; }
#endif
} EventUIParams;

typedef struct EventUI {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    StateProp state;
    EventUIParams params;
    char padC6[0x2];
    int fC8;
    int fCC;
    int fD0;
    unsigned char fD4;
    char padD5[0xB];
} EventUI;

#endif
