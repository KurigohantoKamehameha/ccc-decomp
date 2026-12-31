#ifndef GAME_FIELD_SCENE_H
#define GAME_FIELD_SCENE_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/script_state.h"
#include "game/battle_param.h"

enum FieldFlag {
    FIELD_CONTROLS_ENABLED = 1,
    FIELD_BACKLOG_OPEN = 0x80,
    FIELD_WITHOUT_FLOORS = 0x100,
    FIELD_SHADOWS_ON_TOP = 0x200,
    FIELD_OBJECTS_HIDDEN = 0x1000,
    FIELD_PARTY_DOWN = 0x4000,
    FIELD_MAP_HIDDEN = 0x8000,
    FIELD_LONG_VIEW = 0x80000,
    FIELD_NO_FOOTSTEPS = 0x4000000,
    FIELD_NO_TOUCH_BATTLES = 0x8000000,
    FIELD_NO_OBJECT_COLLISION = 0x10000000
};

enum FieldSceneState {
    FIELD_STATE_IDLE,
    FIELD_STATE_REQUEST_RESIDENT,
    FIELD_STATE_LOAD_RESIDENT,
    FIELD_STATE_REQUEST_LEVEL,
    FIELD_STATE_LOAD_LEVEL,
    FIELD_STATE_REQUEST_MAP,
    FIELD_STATE_LOAD_MAP,
    FIELD_STATE_RUNNING,
    FIELD_STATE_UNLOAD,
    FIELD_STATE_RELEASE_LEVEL,
    FIELD_STATE_RELEASE_RESIDENT,
    FIELD_STATE_FADE_OUT = 13
};

typedef struct FieldScene {
    char pad0[0x4];
    REF(void) children;
    char pad8[0x2C];
    unsigned char done;
    char pad35[0xF];
    REF(void) vtable;
    unsigned int flags;
    int state;
    int areaId;
    int pointTable;
    REF(void) pointNames;
    int scriptTable;
    char pad60[0x4];
    int enemyRank;
    int enemyKind;
    char pad6C[0x4];
    int subScript;
    int redEnemyWins;
    REF(void) screenTask;
    char pad7C[0x4];
    Script script;
    BattleParam battle;
    int f1EC;
    unsigned char skipNext;
    unsigned char padToggle;
    char pad1F2[0x2];
    int fadeOutFrames;
    int fadeInFrames;
    int whiteFade;
    unsigned char scriptFlag;
    char pad201[0x3];
} FieldScene;

#endif
