#include "game/battle.h"

extern "C" {
struct Row { int a[4]; int b[4]; };
extern Row g_BattleCameraPresets[1];
extern void *Battle_vtable[1];
void List_Init(Battle *, void *);
void *BattleSide_Ctor(void *);
void __vec_new(void *, int, int, void *(*)(void *));
void Battle_Init(Battle *, int);
int CharaParam_GetId(int);
Battle *Battle_Ctor(Battle *s, int arg)
{
    List_Init(s, 0);
    *(void **)((char *)s + 0x44) = Battle_vtable;
    s->active = 1;
    s->houguFieldTurns = 0; s->fC0 = 0; s->fC4 = 0; s->fC8 = 0;
    s->battleId = -1;
    s->flags = 0;
    for (int i = 0; i < 4; i++) {
        s->slotIds[i] = -1; s->f68[i] = -1; s->fCC[i] = 0; s->f88[i] = -1; s->f98[i] = 1; s->fA8[i] = -1; s->f78[i] = 0;
    }
    s->fB8 = 0x82;
    s->turnLimit = 0; s->phase = 0; s->script = 0; s->fE4 = 0; s->turn = 0; s->fF0 = 0;
    __vec_new(s->side, 2, 0x10C, BattleSide_Ctor);
    s->f31C = -1; s->track = -1; s->voiceFlags = 0; s->stateFlags = 0; s->f340 = 0; s->f344 = 0; s->timeFlags = 0; s->freezeFrames = 0; s->slowFrames = 0; s->slowRate = 0;
    s->f358 = 0; s->f359 = 1; s->supportSide = 0; s->camera = 0; s->nextShotDelay = -1; s->nextShotId = -1; s->nextShotUnit = 0; s->shotUnit = 0; s->forcedShot = -1; s->extraAttacker = 0; s->f37C = 0; s->judgeResult = -1; s->winFlags = 0;
    s->dropCount = 0; s->rewardMoney = 0; s->f3B0 = 0; s->rewardExp = 0; s->dropItem = -1; s->dropCategory = -1; s->f3C4 = 0; s->endFadeStarted = 0; s->f3CC = 0; s->endDelay = 0; s->hud = 0;
    s->trackPending = 0; s->trackFade = 0; s->cmdSelectStep = 0; s->f42C = 0; s->f430 = 0; s->resuming = 0; s->f438 = 0; s->cmdRolling = 0; s->cmdRollFrame = 0; s->cmdRollFrames = 0; s->extraSkillFlags = 0;
    s->savedNear = 0.0f; s->savedFar = 0.0f;
    Battle_Init(s, arg);
    s->fE4 = 1;
    bool set;
    if (s->battleId == -1) {
        set = 0;
        for (int j = 0; j < 4; j++) {
            if (j == 0) {
                if (s->slotIds[j] == 0x14) {
                    switch (s->fA8[j]) { case 2: s->f78[j] = 1; break; case 4: s->f78[j] = 2; break; case 3: s->f78[j] = 3; break; }
                } else {
                    switch (s->fA8[j]) { case 1: s->f78[j] = 1; break; case 2: s->f78[j] = 2; break; case 3: s->f78[j] = 4; break; case 4: s->f78[j] = 3; break; }
                }
            }
            int v = -1; if (s->f68[j] != -1) v = CharaParam_GetId(s->f68[j] + s->f78[j]); s->slotIds[j] = v;
        }
    } else set = 1;
    if (set) {
        for (int k = 0; k < 4; k++) {
            int id = g_BattleCameraPresets[s->battleId].a[k];
            s->f68[k] = id;
            if (id != -1) {
                s->slotIds[k] = CharaParam_GetId(id);
                s->f88[k] = g_BattleCameraPresets[s->battleId].b[k];
            }
        }
    }
    return s;
}
}
