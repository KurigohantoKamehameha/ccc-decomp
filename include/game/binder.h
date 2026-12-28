#ifndef GAME_BINDER_H
#define GAME_BINDER_H

#include "game/vec.h"

// Where the game files are read from: Binder.bindState, and Binder.switching while it changes.
enum BinderSource {
    BINDER_NONE = 0,
    BINDER_DISC = 1,
    BINDER_SAVED_DATA = 2
};

enum BinderSwitchState {
    BINDER_SWITCH_IDLE = 0,
    BINDER_SWITCH_OPEN = 1,
    BINDER_SWITCH_REOPEN = 2,
    BINDER_SWITCH_WAIT = 3
};

enum CriBinderStatus {
    CRI_BINDER_COMPLETE = 2,
    CRI_BINDER_ERROR = 6
};

enum UmdDriveStat {
    UMD_NOT_PRESENT = 0x1,
    UMD_CHANGED = 0x4,
    UMD_READY = 0x20
};

typedef struct Binder {
    int binder;
    int work;
    int workSize;
    int bindId;
    int f10;
    int bindState;
    int switching;
    int switchState;
    unsigned char usesSaved;
    char pad21[0x3];
    int errorKind;
    unsigned char errorShown;
    unsigned char usesNotice;
    char pad2A[0x2];
} Binder;

#endif
