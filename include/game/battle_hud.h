#ifndef GAME_BATTLE_HUD_H
#define GAME_BATTLE_HUD_H

#include "game/layout.h"
#include "game/panel_surface.h"

typedef struct HudMarker {
    unsigned char on;
    int unit;
    int x;
    int y;
    int z;
    int next;
    int value;
    int digits;
} HudMarker;

typedef struct HudSlot {
    int a;
    int b;
    int c;
    int d;
    int e;
} HudSlot;

typedef struct HudMark {
    unsigned char on;
    int time;
} HudMark;

typedef struct HudTurn {
    int id;
    int time;
    int state;
} HudTurn;

typedef struct BattleHud {
    Layout cmdLayout;
    Layout supportLayout;
    Layout damageLayouts[2];
    Layout resultLayout;
    Layout evenLayout;
    Layout recoveryLayouts[2];
    Layout turnLimitLayout;
    Layout vsLayout;
    Layout l3C0;
    Layout l420;
    Layout helpLayout;
    Surface damageSurfaces[2];
    char resultFade[0x30];
    char messageFade[0x30];
    char dialog[0x130];
    char text[0xC];
    unsigned char f71C;
    char pad71D[0x3];
    int helpFrame;
    int helpSide;
    int helpPart;
    int f72C;
    const char *message;
    int f734;
    int messageStep;
    int messageFrames;
    int cmdPanelKind;
    unsigned char cmdPanelVisible;
    unsigned char resultVisible;
    int evenVisible;
    HudMarker damageMarkers[2];
    HudMarker recoveryMarkers[2];
    unsigned char blinkOn[5];
    float blinkTimer[5];
    int lastActionIdx;
    int supportFlags;
    unsigned char cmdPanelShown;
    int supportKind;
    int supportCursor[3];
    int supportRow[3];
    int supportSkillSlot;
    unsigned char helpVisible;
    int foeCmdCount;
    int revealIndex;
    int revealFrames[6];
    unsigned char revealing;
    int cmdPanelFlags;
    int resultLevel;
    int resultExp;
    int resultMoney;
    int dropCategory;
    int dropItem;
    int f854;
    int f858;
    int resultState;
    int resultFrame;
    int resultPage;
    int resultSkipped;
    int newSkill;
    int skillCount;
    int levelUps;
    int prevLevel;
    int prevMasterMaxMp;
    int prevMaxHp;
    int prevMaxMp;
    int oldParamPoints;
    int logLevel;
    int logFrame;
    int logId;
    HudSlot logSlots[2];
    HudMark supportMarks[6];
    HudTurn logTurns[2];
    unsigned char cmdPanelOpen;
    char pad909[0x3];
    int vsStep;
    unsigned char vsLoaded;
    char pad911[0xF];
    Layout indicator;
    char scrollBar[0x90];
    char scrollStates[0xC0];
    int cmdPanelRequest;
    int logFadeFrame;
    int logFadeState;
    unsigned char turnCountVisible;
    int resultTimer;
    char padAE4[0xC];
} BattleHud;

#endif
