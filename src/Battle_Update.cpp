#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/script.h"

extern "C" {
void List_ClearNoFail_0899F058(int *);
void List_ClearNoFail_0899F0B8(int *);
void List_ClearNoFail_0899F178(int *);
void List_ClearNoFail_0899F238(int *);
void List_ClearNoFail_0899F298(int *);
void List_ClearNoFail_0899F2F8(int *);
void List_ClearNoFail_0899F358(int *);
void List_ClearNoFail_0899F3B8(int *);
void List_ClearNoFail_0899F598(int *);
void List_ClearNoFail_0899F5F8(int *);
void List_ClearNoFail_0899F658(int *);
void List_ClearNoFail_0899F6B8(int *);
void List_ClearNoFail_0899F7D8(int *);
void List_ClearNoFail_0899F898(int *);
void List_ClearNoFail_0899F8F8(int *);
void List_ClearNoFail_0899F958(int *);
void List_ClearNoFail_0899F9B8(int *);
void List_ClearNoFail_0899FA18(int *);
}

inline void Kill(BattleUnit *u)
{
    List_ClearNoFail_0899F058(&u->cameraEvents);
    List_ClearNoFail_0899F0B8(&u->events11DC);
    List_ClearNoFail_0899F178(&u->events11E8);
    List_ClearNoFail_0899F298(&u->events11F4);
    List_ClearNoFail_0899F2F8(&u->events11F8);
    List_ClearNoFail_0899F358(&u->events11FC);
    List_ClearNoFail_0899F3B8(&u->events1200);
    List_ClearNoFail_0899F5F8(&u->events1218);
    List_ClearNoFail_0899F658(&u->events121C);
    List_ClearNoFail_0899F6B8(&u->events1220);
    List_ClearNoFail_0899F7D8(&u->events122C);
    List_ClearNoFail_0899F598(&u->events1214);
    List_ClearNoFail_0899F238(&u->effectEvents);
    List_ClearNoFail_0899F898(&u->events1234);
    List_ClearNoFail_0899F8F8(&u->events1238);
    List_ClearNoFail_0899F958(&u->events123C);
    List_ClearNoFail_0899F9B8(&u->textEvents);
    List_ClearNoFail_0899FA18(&u->events1244);
}
struct Snd;
struct Mg;
struct Eff;

extern "C" {
extern Snd *g_Sound;
extern Mg *g_Camera;
extern Eff *g_BattleFadeEffect;
void Battle_LockMemory(void);
void BattleEffect_Open(int *);
void BattleEffect_StartLoad(void);
void BattleEffect_UpdateUnitPacks(void);
int BattleEffect_IsUnitPacksLoaded(void);
void BattleEffect_RequestCommon(void);
void Battle_Enter(Battle *);
int BattleEffect_IsCommonLoaded(void);
void BattleEffect_UpdateCurrentLoad(void);
int Sound_IsStreamPlaying(Snd *, int);
void Sound_PlayVoice(Snd *, int, int, int, int, int);
void BattleHud_Update(BattleHud *);
void GameCamera_SetMode(Mg *, int, int);
void GameCamera_StartShot(Mg *, int);
void Battle_EndHouguField(Battle *);
void BattleFade_Update(Eff *);
int BattleEffect_GetFieldSlot(void);
int Game_IsCatchUpStep(void);
int BattleEffect_GetField(int);
void FieldMap_Draw(int);
void FieldMap_Update(int);
void BattleUnit_UpdateScript(BattleUnit *);
void Battle_UpdateHits(Battle *);
void Battle_RunSkillHits(Battle *);
void Battle_JudgeNextCmds(Battle *);
void Battle_RunUnitEvents(Battle *);
void BattleHud_ShowEven(BattleHud *);
void GameCamera_StartKeyMove1(Mg *, int);
void GameCamera_StartKeyMove0(Mg *, int);
void GameCamera_UpdateIfDirty(Mg *);
void BattleUnit_ShowDamageNumber(BattleUnit *, int, int, int, int);
void BattleUnit_Update(BattleUnit *);
}

struct Step {
    BattleUnit *const *p;
    int i;

    Step(BattleUnit *const *a, int b) : i(b) { p = a; }
};

inline void KillAll(Battle *s)
{
    int i;
    BattleUnit *w;
    unsigned h;
    int in;
    BattleUnit *const *p;
    i = 0;
    in = 1;
    w = s->units.u[0];
    h = w != 0;
    p = s->units.u;
    do {
        if (i < 0 || !in)
            w = 0;
        else
            w = *p;
        h = w != 0;
        if (h) {
            BattleUnit *cur = ((i < 0 || !in) ? 0 : *p);
            Step st(p, i);
            BattleUnit *u = cur;
            Kill(u);
            p = st.p;
            i = st.i;
        }
        i++;
        in = i < 4;
        p++;
    } while (in);
}

extern "C" void Battle_Update(Battle *battle)
{
    switch (battle->loadState) {
    case 0:
        break;
    case 1:
        Battle_LockMemory();
        BattleEffect_Open(&battle->battleId);
        battle->loadState = 2;
        break;
    case 2:
        BattleEffect_StartLoad();
        battle->loadState = 3;
        break;
    case 3:
        BattleEffect_UpdateUnitPacks();
        if (BattleEffect_IsUnitPacksLoaded()) {
            battle->loadState = 4;
            BattleEffect_RequestCommon();
        }
        break;
    case 4:
        Battle_Enter(battle);
        battle->loadState = 5;
        break;
    case 5: {
        if (!BattleEffect_IsCommonLoaded())
            BattleEffect_UpdateCurrentLoad();
        if (battle->trackPending && !Sound_IsStreamPlaying(g_Sound, 0)) {
            int id = battle->track;
            unsigned char play = 1;
            Sound_PlayVoice(g_Sound, id, 0, play, 0xF, 0x7F);
            battle->trackPending = 0;
        }
        BattleHud_Update(battle->hud);
        if (battle->nextShotId != -1) {
            if (--battle->nextShotDelay < 0) {
                GameCamera_SetMode(g_Camera, 7, 0);
                battle->shotUnit = battle->units.At(battle->nextShotUnit);
                GameCamera_StartShot(g_Camera, battle->nextShotId);
                battle->nextShotId = -1;
                battle->nextShotUnit = 0;
            }
        }
        bool stop = false;
        if (battle->timeFlags & 1) {
            if (--battle->freezeFrames < 0) {
                battle->timeFlags &= ~1;
                battle->f358 = 0;
            }
            stop = 1;
        } else if (battle->timeFlags & 2) {
            int n = --battle->slowFrames;
            if (n < 0)
                battle->timeFlags &= ~2;
            else if (n % battle->slowRate)
                stop = 1;
        }
        if (battle->stateFlags & 0x10)
            Battle_EndHouguField(battle);
        BattleFade_Update(g_BattleFadeEffect);
        int v = BattleEffect_GetFieldSlot();
        if (stop) {
            if (!((unsigned char *)battle)[0x34] && v != 3 && !Game_IsCatchUpStep()) {
                v = BattleEffect_GetField(v);
                if (v)
                    FieldMap_Draw(v);
            }
            return;
        }
        Script_Update((Script *)battle->script, 1);
        if (v != 3) {
            int t = BattleEffect_GetField(v);
            if (t)
                FieldMap_Update(t);
        }
        for (int i = 0; i < 4; i++)
            if (battle->units.Has(i))
                BattleUnit_UpdateScript(battle->units.At(i));
        if (battle->phase == 5)
            Battle_UpdateHits(battle);
        Battle_RunSkillHits(battle);
        if (battle->phase == 5)
            Battle_JudgeNextCmds(battle);
        Battle_RunUnitEvents(battle);
        bool two = false;
        if (battle->endFlags & 1) {
            if (battle->endDelay <= 0) {
                BattleHud_ShowEven(battle->hud);
                battle->endFlags = 0;
                BattleCameraView b = g_Battle->camera->evenView;
                GameCamera_StartKeyMove1(g_Camera, 0);
                if (b.freezeFrames > 0) {
                    battle->freezeFrames = b.freezeFrames;
                    battle->timeFlags |= 1;
                }
                KillAll(battle);
            } else
                battle->endDelay--;
        } else if (battle->endFlags & 2) {
            if (battle->endDelay <= 0) {
                BattleHud_ShowEven(battle->hud);
                battle->endFlags = 0;
                BattleCameraView b = g_Battle->camera->finishView;
                GameCamera_StartKeyMove0(g_Camera, 0);
                if (b.freezeFrames > 0) {
                    battle->freezeFrames = b.freezeFrames;
                    battle->timeFlags |= 1;
                }
                {
                    int i;
                    BattleUnit *w;
                    unsigned h;
                    int in;
                    BattleUnit *const *p;
                    i = 0;
                    in = 1;
                    w = battle->units.u[0];
                    h = w != 0;
                    p = battle->units.u;
                    do {
                        if (i < 0 || !in)
                            w = 0;
                        else
                            w = *p;
                        h = w != 0;
                        if (h) {
                            BattleUnit *cur = ((i < 0 || !in) ? 0 : *p);
                            Step st(p, i);
                            BattleUnit *u = cur;
                            Kill(u);
                            p = st.p;
                            i = st.i;
                        }
                        i++;
                        in = i < 4;
                        p++;
                    } while (in);
                }
                two = 1;
            } else
                battle->endDelay--;
        }
        GameCamera_UpdateIfDirty(g_Camera);
        if (two)
            for (int i = 0; i < 2; i++)
                BattleUnit_ShowDamageNumber(battle->units.At(i), 0xC, 0, 0, 0);
        if (!((unsigned char *)battle)[0x34] && v != 3 && !Game_IsCatchUpStep()) {
            v = BattleEffect_GetField(v);
            if (v)
                FieldMap_Draw(v);
        }
        for (int i = 0; i < 4; i++)
            if (battle->units.Has(i))
                BattleUnit_Update(battle->units.At(i));
        break;
    }
    }
}
