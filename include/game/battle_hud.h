#ifndef GAME_BATTLE_HUD_H
#define GAME_BATTLE_HUD_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/layout.h"
#include "game/panel_surface.h"
#include "game/scroll_bar.h"

// BattleHud::supportFlags
enum BattleHudFlag {
    HUD_SUPPORT_OPEN = 0x1,
    HUD_TURN_LIMIT_SOUND_PLAYED = 0x2,
    HUD_NEW_SKILL_SOUND_WAITS = 0x4
};

// BattleHud::cmdPanelFlags
enum BattleHudCmdPanelFlag {
    HUD_CMD_PANEL_MOTION_REQUESTED = 0x1,
    HUD_CMD_PANEL_MOTION_PLAYS = 0x2
};

typedef struct BattleResultInfo {
    int level;
    int exp;
    int money;
    int dropCategory;
    int dropItem;
    int dropCount;
    int kind;
} BattleResultInfo;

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

// The chain number next to a unit's name; state is one of HUD_CHAIN_*.
typedef struct HudSlot {
    int chain;
    int kind;
    int time;
    int state;
    int once;
} HudSlot;

enum {
    HUD_CHAIN_HIDDEN = -1,
    HUD_CHAIN_SHOW = 0,
    HUD_CHAIN_SHOW_NEXT = 1,
    HUD_CHAIN_CLOSE = 2,
    HUD_CHAIN_SHOWN = 3,
    HUD_CHAIN_OPENING = 4,
    HUD_CHAIN_CLOSING = 5
};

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
    REF(const char) message;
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
    ScrollBar scrollBar;
    ScrollBarState scrollStates[3];
    int cmdPanelRequest;
    int logFadeFrame;
    int logFadeState;
    unsigned char turnCountVisible;
    int resultTimer;
    char padAE4[0xC];
#ifdef __cplusplus
    void ShowTurn(int turn, int frame, int visible)
    {
        logLevel = turn;
        logFrame = frame;
        logId = visible;
    }

    void ShowNotice(int side, int notice)
    {
        logTurns[side].id = notice;
        logTurns[side].state = 0;
        logTurns[side].time = 0;
    }

    void CloseChain(int side)
    {
        logSlots[side].kind = -1;
        logSlots[side].time = 0;
        logSlots[side].state = HUD_CHAIN_CLOSE;
    }

    void CloseChain(int side, int chain)
    {
        logSlots[side].chain = chain;
        CloseChain(side);
    }

    void ShowChain(int side, int chain)
    {
        logSlots[side].chain = chain;
        logSlots[side].kind = -1;
        logSlots[side].time = 0;
        logSlots[side].state = HUD_CHAIN_SHOW;
        logSlots[side].once = 0;
    }

    void ShowChainOnce(int side, int chain)
    {
        if (logSlots[side].once == 0) {
            logSlots[side].chain = chain;
            logSlots[side].kind = -1;
            logSlots[side].time = 0;
            logSlots[side].state = HUD_CHAIN_SHOW;
            logSlots[side].once = 1;
        }
    }

    void ShowNextChain(int side, int chain, int kind)
    {
        logSlots[side].chain = chain;
        logSlots[side].kind = kind;
        logSlots[side].time = 0;
        logSlots[side].state = HUD_CHAIN_SHOW_NEXT;
    }

    bool HasChain(int side) const { return logSlots[side].state != HUD_CHAIN_HIDDEN && logSlots[side].chain != -1; }

    HudSlot *GetSlot(int side)
    {
        HudSlot *slot = logSlots;
        slot += side;
        return slot;
    }

    const HudSlot &GetSlot(int side) const { return logSlots[side]; }
#endif
} BattleHud;

#endif
