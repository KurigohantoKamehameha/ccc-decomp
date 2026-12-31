#ifndef GAME_BATTLE_H
#define GAME_BATTLE_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/action.h"
#include "game/battle_unit.h"
#include "game/task.h"

#ifdef __cplusplus
enum BattleStep {
    BATTLE_STEP_RESOLVE = 0x1,
    BATTLE_STEP_UNIT_ACTIONS = 0x2,
    BATTLE_STEP_EXTRA_ATTACK = 0x4,
    BATTLE_STEP_SUPPORT = 0x8,
    BATTLE_STEP_HOUGU_FIELD_END = 0x10,
    BATTLE_STEP_REVIVE = 0x20,
    BATTLE_STEP_FOE_SKILL = 0x40,
    BATTLE_STEP_SECOND_EXTRA_ATTACK = 0x80,
    BATTLE_STEP_EXTRA_SKILL = 0x100
};

enum BattleTimeFlag {
    BATTLE_TIME_FROZEN = 0x1,
    BATTLE_TIME_SLOW = 0x2,
    BATTLE_TURN_SHOWN = 0x4,
    BATTLE_FOE_ARCHER_USED_HOUGU = 0x8,
    BATTLE_FOE_CHARGE_BROKEN = 0x10,
    BATTLE_FOE_HOUGU_COUNTED = 0x20
};

enum UnitActionFlag {
    UNIT_ACTION_STARTED = 0x1,
    UNIT_ACTION_NONE = 0x2,
    UNIT_ACTION_DONE = 0x4,
    UNIT_ACTION_EVEN = 0x8,
    UNIT_ACTION_BOTH_HIT = 0x10,
    UNIT_ACTION_GUARDS = 0x20,
    UNIT_ACTION_RECOILS = 0x40,
    UNIT_ACTION_WAITS_FOR_FOE = 0x80,
    UNIT_ACTION_NO_COUNTER = 0x100,
    UNIT_ACTION_DELAYED = 0x200,
    UNIT_ACTION_IDLES = 0x400
};

enum BattleResultFlag {
    BATTLE_SIDE_IS_DOWN = 0x1,
    BATTLE_OUT_OF_TURNS = 0x2,
    BATTLE_ESCAPE_CHOSEN = 0x4
};

enum BattleEndFlag {
    BATTLE_ENDS_EVEN = 0x1,
    BATTLE_ENDS_BOTH_HIT = 0x2
};

enum BattleWinFlag {
    BATTLE_PLAYER_WINS_NEXT = 0x1,
    BATTLE_FOE_WINS_NEXT = 0x2,
    BATTLE_PLAYER_FAILS_NEXT = 0x4,
    BATTLE_FOE_FAILS_NEXT = 0x8
};

enum BattleVoiceFlag {
    BATTLE_SAID_FOE_HEALTHY = 0x1,
    BATTLE_SAID_FOE_HURT = 0x2,
    BATTLE_SAID_HOUGU_FORESEEN = 0x4,
    BATTLE_SAID_HOUGU_READY = 0x8,
    BATTLE_SAID_FOE_USED_HOUGU = 0x10
};

enum BattlePerfectFlag {
    BATTLE_IS_PERFECT = 0x1
};

struct BattleUnitArray {
    REF(BattleUnit) u[4];
    BattleUnit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; }
    int Has(int i) const { int r = At(i) != 0; return r; }
};
#endif

typedef struct BattleSide {
    int cmd[6];
    int lastCmds[6];
    unsigned char used[6];
    unsigned char hiddenRolls[6];
    unsigned char paralyzed[6];
    unsigned char freeCmds[6];
    int pickedCmd;
    int cmdCount;
    int mpUsed;
    BattlePattern pattern;
    int houguCount;
    int action;
    unsigned char acting;
    unsigned char skillUsed[6];
    unsigned char prevSkillUsed[6];
    char padCD[0x3];
    int chainCount;
    int chainPos;
    int extraAttackCount;
    int results[6];
    int startHp;
    int supportAction;
    ActionSource support;
#ifdef __cplusplus
    int CountUnused() const
    {
        int count = 0;
        for (int i = 0; i < 6; i++)
            if (!used[i])
                count++;
        return count;
    }
#endif
} BattleSide;

typedef struct BattleLogRequest {
    int kind;
    int chain;
    int chainIndex;
} BattleLogRequest;

typedef TASK_BEGIN(Battle)
    unsigned char active;
    char pad49[0x3];
    int houguFieldTurns;
    int battleId;
    unsigned int flags;
    int slotIds[4];
    int paramIds[4];
    int paramOffsets[4];
    int f88[4];
    int modelVariants[4];
    int costumes[4];
    int battleArea;
    int turnLimit;
    int outcome;
    int actionCount;
    int perfectFlags;
    int unitParams[4];
    int phase;
    int script;
    int loadState;
    int turn;
    int chain;
    int resultFlags;
#ifdef __cplusplus
    union {
        REF(BattleUnit) units[4];
        BattleUnitArray unitArray;
    };
#else
    BattleUnit *units[4];
#endif
    BattleSide side[2];
    int savedTrack;
    int track;
    int actionIdx;
    int voiceFlags;
    int stateFlags;
    int unitFlags[2];
    int helpKinds[2];
    int f340;
    int f344;
    int timeFlags;
    int freezeFrames;
    int slowFrames;
    int slowRate;
    unsigned char f358;
    unsigned char betweenActions;
    char pad35A[0x2];
    int supportSide;
    REF(struct BattleCameraData) camera;
    int nextShotDelay;
    int nextShotId;
    int nextShotUnit;
    REF(BattleUnit) shotUnit;
    int forcedShot;
    int extraAttacker;
    int f37C;
    int judgeResult;
    int winFlags;
    int cameraUnit;
    int cameraPoint;
    float cameraX;
    float cameraY;
    float cameraZ;
    float cameraDist;
    float cameraPitch;
    float cameraYaw;
    float cameraRoll;
    int rewardExp;
    int f3B0;
    int rewardMoney;
    int dropCategory;
    int dropItem;
    int dropCount;
    int f3C4;
    unsigned char endFadeStarted;
    char pad3C9[0x3];
    int endFlags;
    int endDelay;
    unsigned char revived[2];
    char pad3D6[0x2];
    int reviveHpPercent[2];
    REF(struct BattleHud) hud;
    BattleLogRequest logRequests[2];
    unsigned char undying[4];
    int vsType;
    int startVoice;
    int actions[6];
    unsigned char trackPending;
    char pad421[0x3];
    int trackFade;
    int cmdSelectStep;
    int suspended;
    int resumeRequested;
    unsigned char resuming;
    char pad435[0x3];
    int effect;
    unsigned char cmdRolling;
    char pad43D[0x3];
    int cmdRollFrame;
    int cmdRollFrames;
    int extraSkillFlags;
    float savedNear;
    float savedFar;
    int skillSide;
    unsigned char f458;
    char pad459[0x3];
#ifdef __cplusplus
    BattleUnit *GetUnit(int i)
    {
        if (i < 0 || i >= 4)
            return 0;
        REF(BattleUnit) *list = units;
        return list[i];
    }

    BattleSide *GetSide(int i)
    {
        BattleSide *list = side;
        return list + i;
    }

    const BattleSide &Side(int i) const
    {
        const BattleSide *list = side;
        return list[i];
    }

    int GetAction(int i)
    {
        int *list = actions;
        return list[i];
    }

    int GetSkillSide() const { return skillSide; }

    bool HasFlags(int mask) const { return (flags & mask) != 0; }

    bool HasState(int mask) const { return (stateFlags & mask) != 0; }

    void ClearState(unsigned int mask) { stateFlags &= ~mask; }

    void SetNextShot(int delay, int shot, int unit)
    {
        nextShotDelay = delay;
        nextShotId = shot;
        nextShotUnit = unit;
    }
#endif
} Battle;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(Battle) g_Battle;
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
inline BattleUnit *Battle_UnitAt(REF(BattleUnit) *u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline int Battle_CurAction(Battle *b) { int *a = b->actions; return a[b->actionIdx]; }
#endif

#endif
