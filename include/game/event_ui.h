#ifndef GAME_EVENT_UI_H
#define GAME_EVENT_UI_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/state_prop.h"

typedef struct EventUIParams {
    unsigned char finished;
    ByteFlag shown;
#if defined(__cplusplus) && (defined(__GNUC__) || !defined(__SNC__))
    bool operator==(const EventUIParams &o) const { return finished == o.finished && shown == o.shown; }
    bool operator!=(const EventUIParams &o) const { return !(*this == o); }
#endif
} EventUIParams;

typedef struct EventUI {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    ScreenState state;
    EventUIParams params;
    char padC6[0x2];
    int image;
    int motion;
    int partImage;
    unsigned char keepMotion;
    char padD5[0xB];
} EventUI;

#endif
