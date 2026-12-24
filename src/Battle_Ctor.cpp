#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_side_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/battle_globals.h"

extern "C" {
struct Row {
    int a[4];
    int b[4];
};

extern Row g_BattleCameraPresets[1];
void Task_Ctor(Battle *, void *);
void __vec_new(void *, int, int, void *(*)(void *));

Battle *Battle_Ctor(Battle *battle, int arg)
{
    Task_Ctor(battle, 0);
    *(void **)((char *)battle + 0x44) = Battle_vtable;
    battle->active = 1;
    battle->houguFieldTurns = 0;
    battle->outcome = 0;
    battle->actionCount = 0;
    battle->perfectFlags = 0;
    battle->battleId = -1;
    battle->flags = 0;
    for (int i = 0; i < 4; i++) {
        battle->slotIds[i] = -1;
        battle->paramIds[i] = -1;
        battle->unitParams[i] = 0;
        battle->f88[i] = -1;
        battle->modelVariants[i] = 1;
        battle->costumes[i] = -1;
        battle->paramOffsets[i] = 0;
    }
    battle->battleArea = 0x82;
    battle->turnLimit = 0;
    battle->phase = 0;
    battle->script = 0;
    battle->loadState = 0;
    battle->turn = 0;
    battle->resultFlags = 0;
    __vec_new(battle->side, 2, 0x10C, (void *(*)(void *))BattleSide_Ctor);
    battle->savedTrack = -1;
    battle->track = -1;
    battle->voiceFlags = 0;
    battle->stateFlags = 0;
    battle->f340 = 0;
    battle->f344 = 0;
    battle->timeFlags = 0;
    battle->freezeFrames = 0;
    battle->slowFrames = 0;
    battle->slowRate = 0;
    battle->f358 = 0;
    battle->betweenActions = 1;
    battle->supportSide = 0;
    battle->camera = 0;
    battle->nextShotDelay = -1;
    battle->nextShotId = -1;
    battle->nextShotUnit = 0;
    battle->shotUnit = 0;
    battle->forcedShot = -1;
    battle->extraAttacker = 0;
    battle->f37C = 0;
    battle->judgeResult = -1;
    battle->winFlags = 0;
    battle->dropCount = 0;
    battle->rewardMoney = 0;
    battle->f3B0 = 0;
    battle->rewardExp = 0;
    battle->dropItem = -1;
    battle->dropCategory = -1;
    battle->f3C4 = 0;
    battle->endFadeStarted = 0;
    battle->endFlags = 0;
    battle->endDelay = 0;
    battle->hud = 0;
    battle->trackPending = 0;
    battle->trackFade = 0;
    battle->cmdSelectStep = 0;
    battle->suspended = 0;
    battle->resumeRequested = 0;
    battle->resuming = 0;
    battle->effect = 0;
    battle->cmdRolling = 0;
    battle->cmdRollFrame = 0;
    battle->cmdRollFrames = 0;
    battle->extraSkillFlags = 0;
    battle->savedNear = 0.0f;
    battle->savedFar = 0.0f;
    Battle_Init(battle, (BattleParam *)arg);
    battle->loadState = 1;
    bool set;
    if (battle->battleId == -1) {
        set = 0;
        for (int j = 0; j < 4; j++) {
            if (j == 0) {
                if (battle->slotIds[j] == 0x14) {
                    switch (battle->costumes[j]) {
                    case 2:
                        battle->paramOffsets[j] = 1;
                        break;
                    case 4:
                        battle->paramOffsets[j] = 2;
                        break;
                    case 3:
                        battle->paramOffsets[j] = 3;
                        break;
                    }
                } else {
                    switch (battle->costumes[j]) {
                    case 1:
                        battle->paramOffsets[j] = 1;
                        break;
                    case 2:
                        battle->paramOffsets[j] = 2;
                        break;
                    case 3:
                        battle->paramOffsets[j] = 4;
                        break;
                    case 4:
                        battle->paramOffsets[j] = 3;
                        break;
                    }
                }
            }
            int v = -1;
            if (battle->paramIds[j] != -1)
                v = CharaParam_GetId(battle->paramIds[j] + battle->paramOffsets[j]);
            battle->slotIds[j] = v;
        }
    } else
        set = 1;
    if (set) {
        for (int k = 0; k < 4; k++) {
            int id = g_BattleCameraPresets[battle->battleId].a[k];
            battle->paramIds[k] = id;
            if (id != -1) {
                battle->slotIds[k] = CharaParam_GetId(id);
                battle->f88[k] = g_BattleCameraPresets[battle->battleId].b[k];
            }
        }
    }
    return battle;
}
}
