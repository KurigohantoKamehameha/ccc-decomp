#include "game/force_inline.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/chara_flag.h"
#include "game/chara_flag_funcs.h"
#include "game/battle.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/actor_params.h"
#include "game/array_funcs.h"
#include "game/battle_camera.h"
#include "game/battle_camera_funcs.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_effect_paths_funcs.h"
#include "game/battle_event_funcs.h"
#include "game/battle_fade_funcs.h"
#include "game/battle_fade_globals.h"
#include "game/battle_field_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_globals.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_mem_funcs.h"
#include "game/battle_menu_funcs.h"
#include "game/battle_movement.h"
#include "game/battle_param.h"
#include "game/battle_prop_funcs.h"
#include "game/battle_side_funcs.h"
#include "game/battle_start_funcs.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_param_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/enemy_id_funcs.h"
#include "game/enemy_param_funcs.h"
#include "game/field_funcs.h"
#include "game/field_map.h"
#include "game/field_map_funcs.h"
#include "game/file_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/game_flags.h"
#include "game/game_funcs.h"
#include "game/game_state_funcs.h"
#include "game/hougu_field_funcs.h"
#include "game/inventory_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_funcs.h"
#include "game/master_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/pak_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/rng.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/script.h"
#include "game/script_funcs.h"
#include "game/servant_param_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_flags.h"
#include "game/story_vars.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/unit_events.h"
#include "game/var_funcs.h"
#include "game/vec.h"

extern "C" {
extern int g_FoeFlagMask;
extern char s_pack_0000_btl_vs[], s_battle_Script_camSp_dat[1], s_battle_Script_battleSeq_dat[1];
}

int BattleCamera_GetMoveRow(BattleUnit *battleUnit, BattleUnit *battleUnit2)
{
    int r = 2;
    if (Chara_GetKind((Actor *)(*((int *)battleUnit2))) == 1)
        r = 0;
    {
        int v = r;
        if ((BattleUnit *)battleUnit) {
            if (((BattleUnit *)battleUnit)->kind == CHARA_ARCHER || ((BattleUnit *)battleUnit)->kind == CHARA_GILGAMESH)
                v = r + 1;
        }
        return v;
    }
}

struct Hud;

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

void Battle_SetupTurn(Battle *view)
{
    Battle_ResetTurn(view);
    Battle_PickCmds(view, 1);
    int r = Battle_IsAutoBattle();
    if (r) {
        if (Battle_IsKind2FPair()) {
            for (int i = 0; 6 > i; i++)
                view->side[0].cmd[i] = BattleCmd_GetMatchup(view->side[1].cmd[i], 1);
        } else
            Battle_PickCmds(view, 0);
        Battle_PlaceForTurn(view);
        if (!view->turn) {
            BattleHud_OpenCmdPanel((BattleHud *)((Hud *)view->hud), 3, 1, 0, 1);
            while (!Layout_IsMotionStop((Layout *)((Hud *)view->hud)))
                BattleHud_Update((BattleHud *)((Hud *)view->hud));
        }
        for (int i = 0; i < 4; i++) {
            bool has = At(view->units, i) != 0;
            if (has) {
                BattleUnit *ew = At(view->units, i);
                Actor_SetBlinkMode(ew->actor, 2);
            }
        }
    } else {
        Battle_PlaceUnits(view, 2);
        GameCamera_SetMode(g_Camera, 0xB, 0);
        BattleUnit_Show(*view->units, 1, 4, 0);
        if (!view->turn) {
            BattleHud_OpenCmdPanel((BattleHud *)((Hud *)view->hud), 0, 1, 0, 1);
            if (1 == Chara_GetKind(At(view->units, 1)->actor))
                CharaId_IsSilentServant(At(view->units, 1)->kind);
        } else
            BattleHud_OpenCmdPanel((BattleHud *)((Hud *)view->hud), 1, 1, 0, 1);
        for (int i = 0; i < 4; i++) {
            bool has = 0 != At(view->units, i);
            if (has) {
                BattleUnit *ew = At(view->units, i);
                Actor_SetBlinkMode(ew->actor, 0);
            }
        }
    }
}

typedef struct C C;

typedef struct B B;

void Battle_RunSubScript(Battle *battle, int i)
{
    int *entries;
    Script_PrepareSub((Script *)battle->script, (entries = (int *)((Script *)battle->script)->base + 2)[i]);
}

extern "C" {

extern int g_RollCmdActions[1];

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline void AddMp(Battle *battle, int i, int d)
{
    battle->side[i].mpUsed += d;
}

inline bool Trig(int v)
{
    return v == 0;
}

int Battle_RollFoeCmd(Battle *battle, int side, int *act, int idx)
{
    int r = 0;
    int used = 0;
    int back = 0;
    if (Battle_IsCmdRolling(battle)) {
        if (Battle_StepCmdRollTimer(battle)) {
            int o = side == 0;
            int pick = 0;
            if (!battle->side[o].used[idx]) {
                int c = battle->side[o].cmd[idx];
                if (BattleCmd_IsBreak(c)) {
                    used = 1;
                    *act = 1;
                } else if (BattleCmd_IsAttack(c)) {
                    used = 1;
                    *act = 3;
                } else if (BattleCmd_IsGuard(c)) {
                    used = 1;
                    *act = 2;
                } else if (BattleCmd_IsNone(c)) {
                    used = 1;
                    *act = 2;
                } else
                    pick = 1;
            } else {
                pick = 1;
                used = pick;
            }
            if (pick) {
                Rng g;
                unsigned short k = g.Next() % 3u;
                *act = g_RollCmdActions[k];
            }
            if (idx == 5)
                Battle_SetCmdRolling(battle, 0);
            r = 1;
        }
    } else {
        BattleCmd_ChangeByInput(&battle->side[side].pickedCmd, ((BattleHud *)battle->hud));
        if (Trig(((Pad *)&g_Pad)->btn[7].pressed)) {
            Battle_SetCmdRolling(battle, (unsigned char)((void *)1));
            Battle_StartCmdRollTimer(battle, 2);
            back = 1;
        } else if (Trig(((Pad *)&g_Pad)->btn[9].pressed)) {
            switch (battle->side[side].pickedCmd) {
            case 1:
                r = used = 1;
                *act = 1;
                break;
            case 3:
                r = used = 1;
                *act = 3;
                break;
            case 2:
                r = used = 1;
                *act = 2;
                break;
            default:
                if (*act)
                    r = 1;
                break;
            }
        } else if (Trig(((Pad *)&g_Pad)->btn[11].pressed)) {
            {
                int v = (((BattleHud *)battle->hud)->supportFlags & HUD_SUPPORT_OPEN) ^ 1;
                bool on = v != 0;
                BattleHud_OpenSupport(((BattleHud *)battle->hud), on);
            }
            battle->side[side].pickedCmd = 0;
            Pad_Clear((PadRepeat *)((Pad *)&g_Pad));
            Play(0, true);
        }
    }
    if (r)
        Play(3, true);
    else if (back)
        Play(3, true);
    if (used) {
        int v = Battle_GetCmdMpCost(battle, side, idx);
        AddMp(g_Battle, side, -v);
        if (BattleCmd_IsHougu(battle->side[side].cmd[idx])) {
            if (battle->side[0].houguCount > 0)
                battle->side[0].houguCount--;
        }
    }
    return r;
}
}

inline BattleUnit *Get(BattleUnit **v, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return v[i];
}

int Battle_HasDeadUnit(Battle *battle)
{
    int r = 0;
    for (int i = 0; i < 4; i++) {
        int has = Get(((BattleUnit **)&battle->units), i) != 0;
        if (has) {
            BattleUnit *GetValue = Get(((BattleUnit **)&battle->units), i);
            if (GetValue->hasTickResult)
                r = 1;
        }
    }
    return r;
}

int Battle_ShowTickResults(Battle *battle)
{
    if (g_TickResultFrames == 0) {
        int index = 0;
        int inRange = 1;
        BattleUnit **slots = battle->units;
        do {
            if (index < 0 || !inRange ? 0 : *slots) {
                BattleUnit_ShowTickResult(index < 0 || !inRange ? 0 : *slots);
            }
            ++index;
            ++slots;
            inRange = index < 4;
        } while (inRange);
    }

    if (g_TickResultFrames >= 30) {
        return 1;
    }
    ++g_TickResultFrames;
    return 0;
}

void Battle_RequestVsPack(int p0)
{
    BattleEffectPaths_SetVs((BattleEffectPaths *)(p0 + 140), (const char *)(&s_pack_0000_btl_vs));
    int r1 = (int)BattleEffectPaths_GetVsPath((BattleEffectPaths *)(p0 + 140));
    Pak_Request((const char *)r1, 0, -1, 0, 0);
}

void Battle_NewStub(void)
{
}

void Battle_ClearGlobalStub(void)
{
}

void Battle_LockMemory(void)
{
    BattleMem_Lock();
}

void Battle_ReleaseMemory(void)
{
    g_BattleSuspended = 0;
    g_BattleSuspendRequested = 0;
    g_BattleResumeRequested = 0;
    BattleMem_Unlock();
}

void Battle_HandleSuspend(void)
{
    unsigned char a = g_BattleSuspendRequested, b = g_BattleResumeRequested;
    g_BattleSuspendRequested = 0;
    g_BattleResumeRequested = 0;
    void *battle = Battle_Get();
    if (battle) {
        if (b)
            Battle_OnResume((Battle *)battle);
        else if (a || g_BattleSuspended)
            Battle_OnSuspend((Battle *)battle);
    }
}

void Battle_RequestSuspend(void)
{
    g_BattleSuspendRequested = 1;
    g_BattleSuspended = 1;
}

void Battle_RequestResume(void)
{
    g_BattleResumeRequested = 1;
    g_BattleSuspended = 0;
}

int Battle_IsAutoBattle(void)
{
    Battle *result = Battle_Get();
    if (result == 0) {
        return 0;
    }
    if ((result->flags & BATTLE_AUTO) == 0) {
        return 0;
    }
    return 1;
}

int Battle_IsKind2FPair(void)
{
    Battle *battle = Battle_Get();
    if (Battle_IsAutoBattle() && battle) {
        BattleUnit *u[2];
        int i;
        for (i = 0; i < 2; i++)
            u[i] = Battle_UnitAt(battle->units, i);
        if (u[0] && u[1] && u[0]->kind == 0x2F && u[1]->kind == 0x2F)
            return 1;
    }
    return 0;
}

int Battle_ShowsTurnLimit(void)
{
    Battle *r0 = Battle_Get();
    if (r0 == 0) {
        return 0;
    }
    if (r0->turnLimit <= 0) {
        return 0;
    }
    int r1 = Battle_IsAutoBattle();
    if (r1 != 0) {
        return 0;
    }
    return 1;
}

bool Battle_IsFoeFlagged(void)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    BattleUnit **units = battle->units;
    BattleUnit *unit = units[1];
    if (!unit)
        return 0;
    int type = BattleUnit_GetCharaKind(unit);
    if (type == 1) {
        ServantParam servant;
        ServantParam_Ctor((ServantParam *)&servant);
        if (ServantParam_Copy((ServantParam *)&servant, BattleUnit_GetCharaId(unit), -1)) {
            if (servant.rewardFlags & g_FoeFlagMask)
                return 1;
        }
    } else if (type == 2) {
        EnemyParam enemy;
        if (EnemyParam_Copy((EnemyParam *)&enemy, BattleUnit_GetCharaId(unit), 1)) {
            if (enemy.flags & g_FoeFlagMask)
                return 1;
        }
    }
    return 0;
}

int Battle_TestFlags(int p0)
{
    Battle *result = Battle_Get();
    if (result == 0) {
        return 0;
    }
    return ((result->stateFlags & p0) != 0);
}

BattleHud *Battle_GetHud(void)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    return battle->hud;
}

BattleUnit *Battle_GetPlayerUnit(int arg0)
{
    Battle *battle = Battle_Get();
    if (battle) {
        BattleUnit **units = battle->units;
        return units[0];
    }
    return 0;
}

bool Battle_New(BattleParam *battleParam)
{
    if (!g_Battle) {
        Battle_NewStub();
        Battle *r = 0;
        Battle *p = (Battle *)Mem_New(sizeof(Battle));
        if (p) {
            Battle_Ctor(p, (int)battleParam);
            r = p;
        }
        g_Battle = r;
    }
    return g_Battle != 0;
}

void Battle_ClearGlobal(void)
{
    g_Battle = 0;
    Battle_ClearGlobalStub();
}

struct Battle;

Battle *Battle_Get(void)
{
    return g_Battle;
}

void Battle_UpdateTask(Battle *battle)
{
    unsigned char ready = (battle->suspended || battle->resumeRequested) ? 0 : 1;
    if (ready)
        Battle_Update(battle);
    else
        Battle_UpdateResume(battle);
}

void Battle_OnSuspend(Battle *battle)
{
    if (battle->suspended == 0) {
        for (int i = 0; i < 4; i++) {
            BattleUnit *unit = Battle_UnitAt(battle->units, i);
            if (unit)
                BattleUnit_SuspendStub(unit);
        }
        BattleMem_Unlock();
        Game_SetSuspended(true);
        battle->suspended = 1;
    }
}

void Battle_OnResume(Battle *battle)
{
    if (battle->resumeRequested != 0) {
        return;
    }
    battle->resumeRequested = 1;
}

struct NewScript : Script {
    NewScript();
};

struct Hud {
    char d[0xAF0];
    Hud();
};

struct X18 {
    char d[0x18];
    X18();
};

struct Sub {
    int a, b, c;
};

struct EnterB {
    char p[0xE0];
    Script *script;
    char q[0x360 - 0xE4];
    void *camera;
    char r[0x3E0 - 0x364];
    Hud *hud;
    Sub sub[2];
    char s[0x404 - 0x3FC];
    int startVoice;
};

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

void Battle_Enter(Battle *battle)
{
    ((EnterB *)battle)->camera = File_Load(s_battle_Script_camSp_dat, 0, 0, -1, 0, 0);
    ((EnterB *)battle)->script = new NewScript;
    Script_LoadFile(((EnterB *)battle)->script, s_battle_Script_battleSeq_dat);
    Script_PrepareSub(((EnterB *)battle)->script, ((int *)((EnterB *)battle)->script->base)[0]);
    Script_Update(((EnterB *)battle)->script, 1);
    ((EnterB *)battle)->hud = new Hud;
    for (int i = 0; i < 2; i++) {
        ((EnterB *)battle)->sub[i].a = 0;
        ((EnterB *)battle)->sub[i].c = -1;
        ((EnterB *)battle)->sub[i].b = -1;
    }
    new X18;
    ((EnterB *)battle)->startVoice = -1;
}

void Battle_StartEffectLoad(Battle *battle)
{
    BattleEffect_StartLoad();
}

int Battle_IsEffectLoadDone(Battle *battle)
{
    return BattleEffect_IsUnitPacksLoaded();
}

int Battle_BeginVsPhase(Battle *battle)
{
    int ret = 1;
    battle->phase = 1;
    return ret;
}

int Battle_BeginPhase2(Battle *battle, int arg1)
{
    unsigned long new_var;
    int new_var2;
    new_var = 0;
    new_var2 = arg1 & 0xFF;
    battle->phase = 2;
    g_BattlePhase2Arg = new_var2;
    return new_var;
}

int Battle_BeginPhase3(Battle *battle)
{
    int ret = 0;
    battle->phase = 3;
    return ret;
}

int Battle_UpdateDownPhase(Battle *battle)
{
    int result = 0;
    int mode = 6;
    unsigned int flags = battle->resultFlags;
    battle->phase = mode;

    if (flags & BATTLE_SIDE_IS_DOWN) {
        int total = 0;
        unsigned int ready = 0;
        int i = 0;
        BattleUnit **slot = battle->units;

        do {
            BattleUnit *unit = i < 0 || i >= 4 ? 0 : *slot;
            if (BattleUnit_IsDead(unit)) {
                ++total;
                unit = i < 0 || i >= 4 ? 0 : *slot;
                if (unit->state == mode && BattleUnit_IsActionDone(i < 0 || i >= 4 ? 0 : *slot)) {
                    ++ready;
                }
            }
            ++i;
            ++slot;
        } while (i < 2);

        if (total == ready) {
            result = 1;
        }
    } else {
        result = 1;
    }
    return result;
}

int Battle_BeginPhase7(Battle *battle)
{
    battle->phase = 7;
    return 1;
}

unsigned int Battle_UpdateResultPhase(Battle *battle)
{
    unsigned int done = 0;
    battle->phase = 8;
    if (battle->outcome)
        done = 1;
    else if (BattleHud_UpdateResultEnd(battle->hud))
        done = 1;
    return done;
}

static inline int IsFoeKind(int kind)
{
    if (kind == 0 || kind == 1) {
        return 1;
    }
    return 0;
}

static inline int IsPlayerKind(int kind)
{
    if (kind == CHARA_SABER || kind == CHARA_ARCHER || kind == CHARA_CASTER || kind == CHARA_GILGAMESH ||
        kind == CHARA_ELIZABETH_PARTNER) {
        return 1;
    }
    return 0;
}

int Battle_IsMainPair(Battle *battle)
{
    if (battle->outcome != 0) {
        return 0;
    }
    if (battle->resultFlags & BATTLE_OUT_OF_TURNS) {
        return 0;
    }

    BattleUnit **units = battle->units;
    BattleUnit *foe = units[2];
    BattleUnit *player = units[0];
    if (!foe || !player) {
        return 0;
    }

    int foeKind = foe->kind;
    int playerKind = player->kind;
    if (IsFoeKind(foeKind) && IsPlayerKind(playerKind)) {
        return 1;
    }
    return 0;
}

unsigned char Battle_IsKind27LastTurn(Battle *battle)
{
    BattleUnit **units = battle->units;
    return units[1]->kind == CHARA_BB && battle->turn == 10;
}

void Battle_ResetToStart(Battle *battle)
{
    BattleUnit *side = ((BattleUnit *)battle->units);
    BattleUnit_SetState((BattleUnit *)side->actor, 0, 0);
    BattleUnit_SetState((BattleUnit *)side->foe, 0, 0);
    BattleUnit_Show((BattleUnit *)side->actor, 0, 3, 0);
    BattleUnit_Show((BattleUnit *)side->actor, 1, 2, 0);
    BattleUnit_Show((BattleUnit *)side->actor, 0, 0, 0);
    Battle_GetBasePositions(battle, 2, &g_BattleBasePositions[0], &g_BattleBasePositions[1]);
    Battle_PlaceUnits(battle, 2);
}

inline bool HasReturnRun(int kind)
{
    if (kind == 0x11 || kind == 0x12 || kind == 0x13 || kind == 0x14 || kind == 0x26)
        return true;
    return false;
}

extern "C" int Battle_SetReturnSpeed(Battle *battle)
{
    BattleUnit **units = battle->units;
    BattleUnit *unit = units[0];
    unit->speed = 2.0f;
    unit->frames = 10;
    unit = units[1];
    unit->speed = 2.0f;
    unit->frames = 10;
    return HasReturnRun(units[0]->kind);
}

void Battle_RequestDelete(Task *task)
{
    task->pad0[0x34] = 1;
}

extern "C" int Battle_GetDistanceBand(Battle *battle, float distance)
{
    float low = distance - 0.3f;
    if (low <= 2.0f || distance <= 2.0f) {
        return 0;
    } else if (low <= 4.0f || distance + 0.3f <= 4.0f) {
        return 1;
    } else {
        return 2;
    }
}

void Battle_Finish(int p0)
{
    Battle_DecideResult((Battle *)p0);
    Battle_RunSubScript((Battle *)p0, 6);
}

int Battle_TakeNextShot(Battle *battle)
{
    int shot = battle->forcedShot;
    battle->forcedShot = -1;
    return shot;
}

void Battle_Exit(Battle *battle, int f)
{
    if (battle) {
        *(void **)((char *)battle + 0x44) = (void *)Battle_vtable;
        Battle_Cleanup(battle);
        BattleEffect_Close();
        Battle_ReleaseMemory();
        Battle_ClearGlobal();
        Task_Dtor((Task *)(battle), 0);
        if (f & 1)
            Mem_Free(battle);
    }
}

void Battle_Init(Battle *battle, BattleParam *arg)
{
    Field_SetEnabled(0, 1);
    Task_AddChild(g_RootTask, battle);
    Task_SetPriority(battle, 2);
    GameCamera_SetFov(g_Camera, 0.785398185f);
    GameCamera_SetRoll(g_Camera, 0.0f);
    GameCamera_HaltShake(g_Camera);
    Battle_OpenEffects((int)battle);
    g_Battle = battle;
    for (int i = 0; i < 4; i++) {
        battle->units[i] = 0;
        battle->undying[i] = 0;
    }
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
    *(BattleParam *)&battle->battleId = *arg;
    battle->outcome = 0;
    battle->actionCount = 0;
    battle->perfectFlags = 0;
    Battle_ResetCmds(battle);
    Battle_SetChain(battle, 0);
    for (int i = 0; i < 2; i++) {
        battle->revived[i] = 0;
        battle->reviveHpPercent[i] = 0;
        for (int j = 0; j < 6; j++) {
            battle->side[i].lastCmds[j] = 0;
            battle->side[i].prevSkillUsed[j] = 0;
        }
    }
    battle->perfectFlags |= BATTLE_IS_PERFECT;
}

void Battle_Cleanup(Battle *battle)
{
    if (g_BattleFadeEffect) {
        BattleFade_Dtor((int)g_BattleFadeEffect, 3);
        g_BattleFadeEffect = 0;
    }
    if (battle->hud) {
        BattleMenu_Dtor(battle->hud, 3);
        battle->hud = 0;
    }
    if (battle->savedTrack != -1)
        Sound_StopVoice(g_Sound, 0, 0);
    for (int i = 0; i < 4; ++i) {
        if (battle->units[i]) {
            BattleUnit_Dtor(battle->units[i], 3);
            battle->units[i] = 0;
        }
    }
    if (battle->script) {
        Script_Dtor((Script *)battle->script, 3);
        battle->script = 0;
    }
    File_Free(battle->camera);
    Battle_CleanupStub(battle);
    Battle_CloseEffects(battle);
    Field_SetBattleParam((BattleParam *)&battle->battleId);
    Field_RecordPerfectBattle(&battle->outcome);
    Field_SetEnabled(1, 0);
    GameCamera_SetRoll(g_Camera, 0.0f);
    GameCamera_StartRollStep(g_Camera, 0, 0.0f);
    if (!(battle->flags & BATTLE_KEEPS_MUSIC)) {
        if (battle->savedTrack != -1) {
            int play = 1;
            Sound_PlayVoice(g_Sound, (int)(char *)(battle->savedTrack), 0, play, (int)(void *)(30), 127);
        }
    } else {
        Sound_StopVoice(g_Sound, 0, 0);
        CharaData_FreeAll();
    }
}

void Battle_LoadStub(Battle *arg0)
{
}

void Battle_CleanupStub(Battle *arg0)
{
}

void Battle_ResetTurn(Battle *arg0)
{
    Battle_ResetCmds(arg0);
    BattleHud *result = Battle_GetHud();
    if (result == 0) {
        return;
    }
    result->logLevel = 1;
    result->logFrame = 0;
    result->logId = 0;
    BattleHud_ShowTurnCount(result);
    result->logLevel = -1;
    result->logFrame = 0;
    result->logId = -1;
}

struct Units {
    BattleUnit *u[4];

    BattleUnit *At(int i) const
    {
        if (i < 0 || i >= 4)
            return 0;
        return u[i];
    }
};

inline void Se(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

bool Battle_CheckDown(Battle *battle, bool quick)
{
    BattleUnit *unit;
    int who;
    int n = 0;
    bool up = 0;
    Units *lp = ((Units *)battle->units);
    int i = 0;
    Units &l = *lp;
    while (1 >= i) {
        if (Battle_CheckUnitDown(battle, i, quick)) {
            n++;
            if (!quick && i == 1 && 1 == n) {
                unit = l.At(i);
                int v = EnemyId_GetKillCount(unit->kind);
                if (v != -1) {
                    BattleUnit *unit = l.At(i);
                    if (unit) {
                        up = EnemyId_GetRank(BattleUnit_GetCharaId(unit), unit->kind) <
                             (EnemyId_GetRankForKills(BattleUnit_GetCharaId(unit), v + 1));
                    }
                }
            }
        }
        i++;
    }
    if (!quick) {
        who = -1;
        if (battle->revived[0] && battle->revived[1]) {
        } else if (battle->revived[0] && n == 1) {
            who = 0;
            l.u[0]->downed = 1;
        } else if (battle->revived[1] && n == 1) {
            who = 1;
            l.u[1]->downed = 1;
        } else if (2 <= n) {
            BattleUnit_StartAction(l.u[1], 0);
            l.u[1]->downed = 1;
        }
        if (who != -1 && (who == 0 || who == 1)) {
            BattleUnit *unit = l.At(who);
            int hp = Chara_GetMaxHp(unit->actor);
            hp = (int)((hp * battle->reviveHpPercent[who]) / 100.0f);
            Chara_SetHp(unit->actor, hp);
        }
    }
    bool q_any = n > 0;
    if (!quick && q_any) {
        battle->resultFlags |= BATTLE_SIDE_IS_DOWN;
        if (up) {
            BattleHud_SetHelpText(battle->hud, 0, 0);
            BattleHud_HideLog(battle->hud);
            Se(0x4C, 1);
        }
    }
    return q_any;
}

void Battle_DecideResult(Battle *battle)
{
    unsigned int flags = battle->resultFlags;
    if (flags & BATTLE_SIDE_IS_DOWN) {
        void **units = (void **)battle->units;
        if (units[0] && BattleUnit_IsDead((BattleUnit *)units[0])) {
            unsigned int status = battle->perfectFlags;
            battle->outcome = 1;
            battle->perfectFlags = status & ~BATTLE_IS_PERFECT;
        } else {
            battle->outcome = 0;
        }
    } else if (flags & BATTLE_ESCAPE_CHOSEN) {
        unsigned int status = battle->perfectFlags;
        battle->outcome = 2;
        battle->perfectFlags = status & ~BATTLE_IS_PERFECT;
    } else if (flags & BATTLE_OUT_OF_TURNS) {
        unsigned int status = battle->perfectFlags;
        battle->outcome = 2;
        battle->perfectFlags = status & ~BATTLE_IS_PERFECT;
    } else {
        battle->outcome = 0;
    }
}

extern "C" int Battle_HasFoeCharaFlag(Battle *battle)
{
    BattleUnit **units = battle->units;
    if (!units[1])
        return 0;
    CharaFlagEntry *entry = (CharaFlagEntry *)CharaFlag_Find(units[1]->kind);
    if (!entry)
        return 0;
    if (entry->value & 1) {
        return 1;
    } else {
        return 0;
    }
}

void Battle_UpdateResume(Battle *battle)
{
    switch (battle->resumeRequested) {
    case 1:
        if (BattleMem_Lock())
            battle->resumeRequested++;
        break;
    case 2:
        BattleEffect_ReopenPacks();
        battle->resumeRequested++;
        break;
    case 3:
        if (!battle->resuming) {
            for (int i = 0; i < 4; i++) {
                BattleUnit *unit = Battle_UnitAt(battle->units, i);
                if (unit)
                    BattleUnit_RelocateModels(unit);
            }
            EffectSystem_PrepareModels();
            Game_SetSuspended(0);
            battle->resuming = 1;
        }
        break;
    }
}

void Battle_EndResume(Battle *battle)
{
    if (battle->resuming == 0) {
        return;
    }
    battle->suspended = 0;
    battle->resumeRequested = 0;
    battle->resuming = 0;
}

struct Row {
    int a[4];
    int b[4];
};

extern "C" {
extern Row g_BattleCameraPresets[1];
}

static inline void SetupSlotCharacters(Battle *battle, bool &set)
{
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
}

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
    __vec_new(battle->side, 2, 0x10C, BattleSide_Ctor);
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
    SetupSlotCharacters(battle, set);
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

inline bool Has(BattleUnit **u, int i)
{
    bool r = At(u, i) != 0;
    return r;
}

inline int Nine(Battle *battle)
{
    int r = 9;
    if ((battle->flags & 8) && battle->turnLimit != 1)
        r = 4;
    return r;
}

inline int Rest(Battle *battle, int q, Actor *actor)
{
    int r = 7;
    if (q != 0x28) {
        r = 8;
        if (q != 0x27) {
            if (actor->charaId == 0x43 || actor->charaId == 0x45)
                r = 9;
            else {
                r = 0;
                if (!(battle->flags & 8) || battle->turnLimit == 1)
                    r = 1;
            }
        }
    }
    return r;
}

inline int Rm(Battle *battle, int q, Actor *actor)
{
    int r;
    if (q == 0x21)
        r = 0;
    else if (q == 0x2D || q == 0x15)
        r = 10;
    else if (q == 0x18 || q == 0x20 || q == 0x22 || q == 0x23 || q == 0x25 || q == 0x2A || q == 0x2B || q == 0x2C ||
             q == 0x2E || q == 0x1F)
        r = Nine(battle);
    else
        r = Rest(battle, q, actor);
    return r;
}

inline int Main(Battle *battle, int q, Actor *actor)
{
    int r;
    if (q == 0x2F)
        r = 4;
    else if (q == 0x19)
        r = 2;
    else if (q == 0x18 && actor->charaId == 0x67)
        r = 4;
    else
        r = Rm(battle, q, actor);
    return r;
}

inline int Def(int q)
{
    int r = 2;
    if (q == 0x5C || q == 0x5D || q == 0x5E || q == 0x5F || q == 0x60)
        r = 3;
    return r;
}

inline int Both(Battle *battle, int *k, Actor *actor)
{
    int c = k[2];
    if ((c == 2 && k[3] == 3) || (k[3] == 2 && c == 3))
        return 6;
    if (k[0] == CHARA_GAWAIN && k[1] == CHARA_BB_MOONCANCER && c == 0xB)
        return 6;
    if (k[0] == 0x2F || k[1] == 0x2F)
        return 1;
    return Main(battle, k[1], actor);
}

int Battle_GetVsType(Battle *battle)
{
    int kinds[4];
    BattleUnit **us = battle->units;
    BattleUnit *u;
    int k;
    for (int i = 0; i < 4; i++) {
        k = -1;
        if (Has(us, i)) {
            u = At(us, i);
            k = u->kind;
        }
        kinds[i] = k;
    }
    BattleUnit *unit = us[0];
    BattleUnit *c = us[1];
    int ka = -1;
    if (unit)
        ka = Chara_GetKind(unit->actor);
    Actor *actor = 0;
    int kc = -1;
    if (c) {
        actor = c->actor;
        kc = Chara_GetKind(actor);
    }
    int r;
    if (!unit)
        r = 2;
    else if (ka == 1 && kc == 1)
        r = Both(battle, kinds, actor);
    else
        r = Def(kinds[1]);
    return r;
}

inline void Kill(BattleUnit *unit)
{
    List_ClearNoFail_0899F058((ListHead *)&unit->cameraEvents);
    List_ClearNoFail_0899F0B8((ListHead *)&unit->events11DC);
    List_ClearNoFail_0899F178((ListHead *)&unit->events11E8);
    List_ClearNoFail_0899F298((ListHead *)&unit->events11F4);
    List_ClearNoFail_0899F2F8((ListHead *)&unit->events11F8);
    List_ClearNoFail_0899F358((ListHead *)&unit->events11FC);
    List_ClearNoFail_0899F3B8((ListHead *)&unit->events1200);
    List_ClearNoFail_0899F5F8((ListHead *)&unit->events1218);
    List_ClearNoFail_0899F658((ListHead *)&unit->events121C);
    List_ClearNoFail_0899F6B8((ListHead *)&unit->events1220);
    List_ClearNoFail_0899F7D8((ListHead *)&unit->events122C);
    List_ClearNoFail_0899F598((ListHead *)&unit->events1214);
    List_ClearNoFail_0899F238((ListHead *)&unit->effectEvents);
    List_ClearNoFail_0899F898((ListHead *)&unit->events1234);
    List_ClearNoFail_0899F8F8((ListHead *)&unit->events1238);
    List_ClearNoFail_0899F958((ListHead *)&unit->events123C);
    List_ClearNoFail_0899F9B8((ListHead *)&unit->textEvents);
    List_ClearNoFail_0899FA18((ListHead *)&unit->events1244);
}

struct Step {
    BattleUnit *const *p;
    int i;

    Step(BattleUnit *const *a, int b) : i(b) { p = a; }
};

inline void KillAll(Battle *battle)
{
    int i;
    BattleUnit *unit;
    unsigned h;
    int in;
    BattleUnit *const *p;
    i = 0;
    in = 1;
    unit = battle->unitArray.u[0];
    h = unit != 0;
    p = battle->unitArray.u;
    do {
        if (i < 0 || !in)
            unit = 0;
        else
            unit = *p;
        h = unit != 0;
        if (h) {
            BattleUnit *cur = ((i < 0 || !in) ? 0 : *p);
            Step st(p, i);
            BattleUnit *unit = cur;
            Kill(unit);
            p = st.p;
            i = st.i;
        }
        i++;
        in = i < 4;
        p++;
    } while (in);
}

FORCE_INLINE void FreezeAndStopUnits(Battle *battle, const BattleCameraView &b)
{
    if (b.freezeFrames > 0) {
        battle->freezeFrames = b.freezeFrames;
        battle->timeFlags |= BATTLE_TIME_FROZEN;
    }
    {
        int i;
        BattleUnit *unit;
        unsigned h;
        int in;
        BattleUnit *const *p;
        i = 0;
        in = 1;
        unit = battle->unitArray.u[0];
        h = unit != 0;
        p = battle->unitArray.u;
        do {
            if (i < 0 || !in)
                unit = 0;
            else
                unit = *p;
            h = unit != 0;
            if (h) {
                BattleUnit *cur = ((i < 0 || !in) ? 0 : *p);
                Step st(p, i);
                BattleUnit *unit = cur;
                Kill(unit);
                p = st.p;
                i = st.i;
            }
            i++;
            in = i < 4;
            p++;
        } while (in);
    }
}

FORCE_INLINE void UpdateRunningBattle(Battle *battle, int v)
{
    Script_Update((Script *)battle->script, 1);
    if (v != 3) {
        int t = BattleEffect_GetField(v);
        if (t)
            FieldMap_Update((FieldMapView *)t);
    }
    for (int i = 0; i < 4; i++)
        if (battle->unitArray.Has(i))
            BattleUnit_UpdateScript(battle->unitArray.At(i));
    if (battle->phase == 5)
        Battle_UpdateHits(battle);
    Battle_RunSkillHits(battle);
    if (battle->phase == 5)
        Battle_JudgeNextCmds(battle);
    Battle_RunUnitEvents(battle);
    bool two = false;
    if (battle->endFlags & BATTLE_ENDS_EVEN) {
        if (battle->endDelay <= 0) {
            BattleHud_ShowEven(battle->hud);
            battle->endFlags = 0;
            BattleCameraView b = g_Battle->camera->evenView;
            GameCamera_StartKeyMove1((int)g_Camera, 0);
            if (b.freezeFrames > 0) {
                battle->freezeFrames = b.freezeFrames;
                battle->timeFlags |= BATTLE_TIME_FROZEN;
            }
            KillAll(battle);
        } else
            battle->endDelay--;
    } else if (battle->endFlags & BATTLE_ENDS_BOTH_HIT) {
        if (battle->endDelay <= 0) {
            BattleHud_ShowEven(battle->hud);
            battle->endFlags = 0;
            BattleCameraView b = g_Battle->camera->finishView;
            GameCamera_StartKeyMove0((int)g_Camera, 0);
            FreezeAndStopUnits(battle, b);
            two = 1;
        } else
            battle->endDelay--;
    }
    GameCamera_UpdateIfDirty(g_Camera);
    if (two)
        for (int i = 0; i < 2; i++)
            BattleUnit_ShowDamageNumber(battle->unitArray.At(i), 0xC, 0, 0, 0);
}

void Battle_Update(Battle *battle)
{
    switch (battle->loadState) {
    case 0:
        break;
    case 1:
        Battle_LockMemory();
        BattleEffect_Open((int)&battle->battleId);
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
                battle->shotUnit = battle->unitArray.At(battle->nextShotUnit);
                GameCamera_StartShot(g_Camera, battle->nextShotId);
                battle->nextShotId = -1;
                battle->nextShotUnit = 0;
            }
        }
        bool stop = false;
        if (battle->timeFlags & BATTLE_TIME_FROZEN) {
            if (--battle->freezeFrames < 0) {
                battle->timeFlags &= ~BATTLE_TIME_FROZEN;
                battle->f358 = 0;
            }
            stop = 1;
        } else if (battle->timeFlags & BATTLE_TIME_SLOW) {
            int n = --battle->slowFrames;
            if (n < 0)
                battle->timeFlags &= ~BATTLE_TIME_SLOW;
            else if (n % battle->slowRate)
                stop = 1;
        }
        if (battle->stateFlags & BATTLE_STEP_HOUGU_FIELD_END)
            Battle_EndHouguField(battle);
        BattleFade_Update((BattleFade *)g_BattleFadeEffect);
        int v = BattleEffect_GetFieldSlot();
        if (stop) {
            if (!((unsigned char *)battle)[0x34] && v != 3 && !Game_IsCatchUpStep()) {
                v = BattleEffect_GetField(v);
                if (v)
                    FieldMap_Draw((FieldMap *)v);
            }
            return;
        }
        UpdateRunningBattle(battle, v);
        if (!((unsigned char *)battle)[0x34] && v != 3 && !Game_IsCatchUpStep()) {
            v = BattleEffect_GetField(v);
            if (v)
                FieldMap_Draw((FieldMap *)v);
        }
        for (int i = 0; i < 4; i++)
            if (battle->unitArray.Has(i))
                BattleUnit_Update(battle->unitArray.At(i));
        break;
    }
    }
}

inline BattleSideCopy *Ptr(Battle *battle, int i)
{
    BattleSideCopy *side = ((BattleSideCopy *)&battle->side);
    return side + i;
}

inline BattleSideCopy GetSide(Battle *battle, int i)
{
    if (i >= 0 && i < 2)
        return *Ptr(battle, i);
    BattleSideCopy t;
    return t;
}

extern BattleSideCopy Battle_GetSide(int i)
{
    Battle *b = Battle_Get();
    if (b)
        return GetSide(b, i);
    BattleSideCopy t;
    return t;
}

void Battle_PrepareUnitHit(Battle *battle, int index, int slot, int kind)
{
    BattleUnit *unit = Battle_UnitAt(battle->units, index);
    int special = (battle->unitFlags[index] & UNIT_ACTION_BOTH_HIT) != 0;
    bool guarding = (unit->condFlags & UNIT_COND_FOE_GUARDS) != 0;
    BattleUnit_PrepareHit(unit, special, guarding, slot, kind);
}

inline bool Has(const Battle *self, int m)
{
    return (self->flags & m) != 0;
}

struct Un : BattleUnit {
    Un(int i) { BattleUnit_Ctor(this, i); }

    void *operator new(unsigned n) { return Mem_New(n); }
};

inline int Cl6(int v)
{
    int r = 0;
    bool n = v < 0;
    if (!n) {
        r = 6;
        if (!(r < v))
            r = v;
    }
    return r;
}

inline void Heal(Actor *actor)
{
    Chara_SetHp(actor, Chara_GetMaxHp(actor));
    Chara_SetMp(actor, Chara_GetMaxMp(actor));
}

static inline void HealUnitsAtStart(Battle *view)
{
    if (view->flags & 8) {
        for (int i = 0; i < 4; i++) {
            int has = view->unitArray.At(i) != 0;
            if (has) {
                BattleUnit *unit;
                unit = view->unitArray.At(i);
                Heal(unit->actor);
            }
        }
    } else if (view->flags & (BATTLE_FROM_FIELD | BATTLE_FROM_EVENT)) {
        if (Flag_Get(0x14B8))
            for (int i = 0; i < 4; i++)
                if (i != 0 && i != 2) {
                    BattleUnit *unit = view->unitArray.At(i);
                    if (unit) {
                        Actor *actor = unit->actor;
                        if (actor)
                            Heal(actor);
                    }
                }
    }
}

FORCE_INLINE void ApplyStartFlags(Battle *view)
{
    Battle_ResetCmds(view);
    Battle_StartBgm(view);
    if (Flag_Get(0x14BA))
        view->flags |= 0x1000;
    if (g_Battle->flags & BATTLE_ZONE_TRAP_ON)
        view->effect = (int)EffectSystem_Create(0x22C300B, 1);
    if (view->flags & BATTLE_ENEMY_STUNNED)
        BattleUnit_TryAddEffect(view->unitArray.At(1), 9, 0xFF, 0, 1, 1, 0, 0, 0);
    if (view->flags & BATTLE_ENEMY_STUNNED_LONGER)
        BattleUnit_TryAddEffect(view->unitArray.At(1), 9, 0xFF, 0, 1, 2, 0, 0, 0);
    if (view->flags & BATTLE_UNLOCKS_HOUGU) {
        if (view->unitArray.At(0)->kind == CHARA_SABER)
            Flag_Set(FLAG_SABER_SKILLS_OPEN, 1);
        else if (view->unitArray.At(0)->kind == CHARA_ARCHER)
            Flag_Set(FLAG_ARCHER_SKILLS_OPEN, 1);
        else if (view->unitArray.At(0)->kind == CHARA_CASTER)
            Flag_Set(FLAG_CASTER_SKILLS_OPEN, 1);
        else if (view->unitArray.At(0)->kind == CHARA_GILGAMESH)
            Flag_Set(FLAG_GILGAMESH_SKILLS_OPEN, 1);
        BattleEffect_SetFieldSlot(3);
    }
    view->vsType = Battle_GetVsType(view);
    HealUnitsAtStart(view);
    for (int i = 0; i < 4; i++) {
        int has = view->unitArray.At(i) != 0;
        if (has) {
            BattleUnit_StartAction(view->unitArray.At(i), 0);
            BattleUnit_UpdateScript(view->unitArray.At(i));
        }
    }
}

int Battle_Load(Battle *view)
{
    int res = 0;
    (&g_GameState)->flags |= GAME_DUNGEON;
    bool q = Has(view, 0x10), p = (view->flags & 8) != 0;
    BattleEffect_SetFieldSlot(0);
    BattleEffect_SetBaseFieldSlot(0);
    FieldMap *h = (FieldMap *)BattleEffect_GetField(0);
    if (h)
        FieldMap_Load(h, view->battleArea, q, p);
    bool ok[4];
    int snd[2];
    Vec3WA pos[4];
    snd[0] = -1;
    snd[1] = -1;
    int n = 0;
    for (int i = 0; i < 4; i++) {
        if (view->slotIds[i] != -1) {
            view->unitArray.u[i] = new Un(i);
            int c = view->unitParams[i];
            ok[i] = c != 0;
            BattleUnit_Load(view->unitArray.At(i), view->slotIds[i], view->paramIds[i] + view->paramOffsets[i], c, -1,
                view->costumes[i], view->modelVariants[i]);
            if (view->slotIds[i] == 0x11)
                snd[n++] = 0xAA;
            else if (view->slotIds[i] == 0x12)
                snd[n++] = 0xAB;
            else if (view->slotIds[i] == 0x13)
                snd[n++] = 0xAC;
            else if (view->slotIds[i] == 0x14)
                snd[n++] = 0xAD;
            else if (view->slotIds[i] == 0x21)
                snd[n++] = 0xAE;
            else if (view->slotIds[i] == 0x2D)
                snd[n++] = 0xAF;
        } else
            view->unitArray.u[i] = 0;
    }
    BattleEffect_SetHouguFieldIds((int)snd, n);
    Battle_LoadStub(view);
    Battle_GetUnitPositions(view, 3, (UnitPosition *)pos);
    FieldMap *h2 = (FieldMap *)BattleEffect_GetField(0);
    for (int i = 0; i < 4; i++) {
        int has = view->unitArray.At(i) != 0;
        if (has) {
            BattleUnit *unit;
            if (h2) {
                unit = view->unitArray.At(i);
                unit->fieldLink = (int)h2->extraFile;
            }
            unit = view->unitArray.At(i);
            unit->position = pos[i];
            BattleUnit_Update(view->unitArray.At(i));
            if (i == 0 || i == 2) {
                unit = view->unitArray.At(i);
                unit->foeIndex = 1;
                BattleUnit_SetFoe(unit, 1);
            } else {
                unit = view->unitArray.At(i);
                unit->foeIndex = 0;
                BattleUnit_SetFoe(unit, 0);
            }
            if (i == 0) {
                BattleUnit_SetMaster(view->unitArray.At(i), 2);
                if (view->unitArray.At(2)) {
                    int a = (int)view->unitArray.At(2)->actor;
                    unit = view->unitArray.At(i);
                    unit->actor->leader = (Actor *)a;
                }
            } else if (i == 1) {
                BattleUnit_SetMaster(view->unitArray.At(i), 3);
                if (view->unitArray.At(3)) {
                    int a = (int)view->unitArray.At(3)->actor;
                    unit = view->unitArray.At(i);
                    unit->actor->leader = (Actor *)a;
                }
            }
            if (i == 2)
                BattleUnit_SetServant(view->unitArray.At(i), 0);
            else if (i == 3)
                BattleUnit_SetServant(view->unitArray.At(i), 1);
            if (!ok[i]) {
                unit = view->unitArray.At(i);
                Chara_FillMp(unit->actor, 1, 1);
            }
            if (i == 0) {
                if ((unit = view->unitArray.At(i), unit->kind) == 0x12) {
                    bool z = 0;
                    for (int j = 0; j < 6; j++) {
                        unit = view->unitArray.At(i);
                        int k = Chara_GetExtraSkill(unit->actor, j, z);
                        if (SkillData_Get0E(k) == 0x1B && SkillData_Get12(k) == 0x2D) {
                            BattleUnit *unit = view->unitArray.At(i);
                            if (unit->chargeLevel < 0xA) {
                                unit->chargeLevel++;
                                unit->chargeLevel = Cl6(unit->chargeLevel);
                            }
                        }
                    }
                } else if ((unit = view->unitArray.At(i), unit->kind) == 0x11) {
                    bool z = 0;
                    for (int j = 0; j < 6; j++) {
                        unit = view->unitArray.At(i);
                        int k = Chara_GetExtraSkill(unit->actor, j, z);
                        if (SkillData_Get0E(k) == 0x1B && SkillData_Get12(k) == 0x30) {
                            unit = view->unitArray.At(i);
                            unit->chainRateBonus = SkillData_Get10(k);
                        }
                    }
                }
            }
            if (i == 1) {
                if ((unit = view->unitArray.At(i), unit->kind) == 0x27 ||
                    (unit = view->unitArray.At(i), unit->kind) == 0x28)
                    view->forcedShot = 1;
                if ((unit = view->unitArray.At(i), unit->actor)->charaId == 0x55 ||
                    (unit = view->unitArray.At(i), unit->actor)->charaId == 0x56)
                    BattleUnit_TryAddEffect(view->unitArray.At(i), 0x22, 0xFF, 0, 3, 0, 0, 0, 0);
            }
        }
    }
    ApplyStartFlags(view);
    return res;
}

inline int RollPercent(Rng &rng)
{
    return rng.Next() % 100 + 1;
}

inline int Max(const int &a, const int &b)
{
    return a < b ? b : a;
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

static inline void ScaleExpByLevel(int aa, int l1, int l0, int ex, int &v)
{
    if (l1 < 0x63) {
        int d = l1 - l0;
        if (d <= 0)
            v = ex;
        else if (d < 6) {
            v = ex;
            for (int k = 0; k < d; k++)
                v = (int)(float)v;
        } else
            v = (int)(float)ex;
        v = (int)((float)(v * (aa + 100)) / 100.0f);
    }
}

static inline void FillBattleResult(
    Battle *battle, BattleResultInfo &z, BattleUnitArray &l, int l1, int one, int kd, int m1)
{
    for (int i = 0; i < 4; i++) {
        BattleUnit *unit = l.At(i);
        if (unit)
            unit->AddDamage(unit->turnDamage);
    }
    int k;
    if (battle->perfectFlags & BATTLE_IS_PERFECT) {
        if (l.u[1]->kind != 0x2F)
            Var_AddClamp(VAR_PERFECT_WINS, 1, 0, 9999999);
        k = 0;
    } else {
        if (Chara_GetHpPercent((Actor *)((int)l.u[0]->actor)) <= 30.0f)
            k = 2;
        else
            k = 1;
    }
    if (EnemyId_IsGroup6FMember(l.u[1]->GetKind()))
        Var_AddClamp(0x26, 1, 0, 9999999);
    if (m1 != -1)
        Var_AddClamp(0x2A, 1, 0, 9999999);
    Var_AddClamp(0x28, l.u[0]->totalDamage, 0, 9999999);
    Var_AddClamp(0x2E, l.u[1]->totalDamage, 0, 9999999);
    if (Chara_GetKind((Actor *)((int)l.u[1]->actor)) != 1 || CharaId_IsSilentServant(l.u[1]->kind)) {
        if (k == 0)
            BattleUnit_PlayVoice(l.u[0], 0x19, 0);
        else if (k == 1)
            BattleUnit_PlayVoice(l.u[0], 0x1A, 0);
        else if (k == 2)
            BattleUnit_PlayVoice(l.u[0], 0x1B, 0);
    }
    z.level = l1;
    z.exp = battle->rewardExp;
    z.money = battle->rewardMoney;
    z.dropCategory = battle->dropCategory;
    z.dropItem = battle->dropItem;
    z.dropCount = one;
    z.kind = kd;
    BattleHud_StartResult(battle->hud, z);
}

void Battle_StartResult(Battle *battle)
{
    BattleResultInfo z;
    int a, b;
    battle->phase = 8;
    BattleHud_SetHelpText(battle->hud, 0, 0);
    ScreenFx_SetFilterOn(0);
    if (!battle->outcome) {
        int aa, zz, mm;
        mm = 0;
        aa = 0;
        zz = 0;
        BattleUnitArray &l = battle->unitArray;
        if (l.u[0]->GetKind() == CHARA_SABER || l.u[0]->GetKind() == CHARA_CASTER ||
            l.u[0]->GetKind() == CHARA_ARCHER || l.u[0]->GetKind() == CHARA_GILGAMESH) {
            bool z0 = 0;
            for (int j = 0; j < 6; j++) {
                int sk = Chara_GetExtraSkill((Actor *)((int)l.u[0]->actor), j, z0);
                if (SkillData_Get0E(sk) == 0x1A) {
                    if (SkillData_Get12(sk) == 0x29)
                        mm = SkillData_Get10(sk);
                    else if (SkillData_Get12(sk) == 0x2C) {
                        int p = SkillData_Get10(sk);
                        int h = Chara_GetMaxMp((Actor *)((int)l.u[0]->actor));
                        h = (int)((float)(h * p) / 100.0f);
                        Chara_AddMp((Actor *)((int)l.u[0]->actor), h);
                    } else if (SkillData_Get12(sk) == 0x2B) {
                        int p = SkillData_Get10(sk);
                        int h = Chara_GetMaxHp((Actor *)((int)l.u[0]->actor));
                        h = (int)((float)(h * p) / 100.0f);
                        Chara_AddHp((Actor *)((int)l.u[0]->actor), h);
                    } else if (SkillData_Get12(sk) == 0x28)
                        zz = SkillData_Get10(sk);
                    else if (SkillData_Get12(sk) == 0x2A)
                        aa = SkillData_Get10(sk);
                }
            }
        }
        int l1 = 1, l0;
        if (l.u[2])
            l1 = Chara_GetLevel((Actor *)((int)l.u[2]->actor));
        if (l.u[3])
            l0 = Chara_GetLevel((Actor *)((int)l.u[3]->actor));
        else
            l0 = Chara_GetLevel((Actor *)((int)l.u[1]->actor));
        int one = 0;
        if (l.u[2]) {
            a = 0;
            b = 0;
            Master_GetEquipMpEffects(l.u[2]->actor, &a, &b, 0);
            one = l.u[2]->kind == 1;
        }
        int kd = 0;
        if (l.u[0]->GetKind() == CHARA_SABER)
            kd = 0;
        else if (l.u[0]->GetKind() == CHARA_ARCHER)
            kd = 1;
        else if (l.u[0]->GetKind() == CHARA_CASTER)
            kd = 2;
        else
            kd = 3;
        BattleUnit *foe = l.u[1];
        int ex = Chara_GetExp((Actor *)((int)foe->actor));
        int v = 0;
        ScaleExpByLevel(aa, l1, l0, ex, v);
        v = Max(v, 0);
        battle->rewardExp = v;
        battle->rewardExp = Clamp(battle->rewardExp, 0, 99999);
        int g = (int)((float)(Chara_GetMoney((Actor *)((int)l.u[1]->actor)) * 100) / 100.0f);
        if (!Save_GetDifficulty())
            g = (int)((float)g * 125.0f / 100.0f);
        if (zz > 0)
            g = (int)((float)g * ((float)(zz + 100) / 100.0f));
        battle->rewardMoney = g;
        int r = Chara_GetDropRate((Actor *)((int)l.u[1]->actor));
        int lk = Chara_GetLuck((Actor *)((int)l.u[0]->actor));
        float m;
        if (!Save_GetDifficulty())
            m = 1.25f;
        else
            m = 1.0f;
        int x;
        {
            int y = (int)((float)(r * (lk + 0xFF)) / 255.0f * (float)(mm + 100) / 100.0f * m);
            x = Clamp(y, 0, 100);
        }
        {
            Rng rn;
            if (x >= RollPercent(rn)) {
                float q = (float)Chara_GetRareDropRate((Actor *)((int)l.u[1]->actor)) / 255.0f;
                int w = (int)(q * 100.0f) >= RollPercent(rn);
                int it = Chara_GetDropKind((Actor *)((int)l.u[1]->actor), w);
                int n = Clamp(Chara_GetDropId((Actor *)((int)l.u[1]->actor), w), 0, 5);
                battle->dropCategory = it;
                battle->dropItem = n;
                battle->dropCount = 1;
                if (battle->dropCategory != -1 && battle->dropItem != -1 && battle->dropCount > 0)
                    Inventory_Add(battle->dropCategory, battle->dropItem, battle->dropCount);
            }
        }
        int m1 = EnemyId_GetIndex(l.u[1]->kind);
        if (m1 != -1) {
            ((int *)&g_Save.enemyKills)[m1]++;
            ((int *)&g_Save.enemyKills)[m1] = Clamp(((int *)&g_Save.enemyKills)[m1], 0, 255);
        }
        FillBattleResult(battle, z, l, l1, one, kd, m1);
    }
}

void Battle_StartFromField(Actor *actor, Actor *actor2, int a2, int a3, int a4, int a5, float angle)
{
    Field_StartBattle((int)actor, (int)actor2, a2, a3, angle);
    BattleStart_SetFlags(a4);
    BattleStart_SetParam(a5);
    GameState_Set(0);
    BattleParam param = Field_GetBattleParam();
    Battle_New(&param);
}

struct EventActor {
    char pad00[0x1C04];
    virtual void Refresh();
    virtual void Draw();
};

struct DrawCommand {
    int op;
    void (*callback)(int);
    int actor;
};

void BattleEvent_UpdateDisplay(BattleUnit *unit, bool submit)
{
    if (unit->actor && unit->visible) {
        BattleUnit_ShowEffects(unit, 4, 1);
        ((EventActor *)unit->actor)->Draw();
        if (submit && BattleUnit_HasShadow(unit->state, unit->kind)) {
            RenderQueue_Select(1);
            int actor = (int)unit->actor;
            DrawCommand *cmd = (DrawCommand *)*g_RenderQueue;
            cmd->op = 27;
            cmd->callback = BattleUnit_DrawShadow;
            cmd->actor = actor;
            *g_RenderQueue += sizeof(DrawCommand);
            *(int *)*g_RenderQueue = 0;
        }
    } else if (!unit->visible) {
        BattleUnit_ShowEffects(unit, 4, 0);
    }
    if ((unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) && unit->state == 31) {
        Battle *battle = Battle_Get();
        if (!battle || ((unsigned char *)battle)[0x48])
            Layout_Draw((Layout *)unit->layout);
    }
    if (unit->prop) {
        int enabled = 1;
        if (unit->kind == CHARA_KIARA && (!unit->visible || !unit->propVisible))
            enabled = 0;
        if (enabled) {
            BattleUnit_ShowEffects(unit, 0x100, 1);
            BattleProp_Draw((BattleProp *)unit->prop);
        } else {
            BattleUnit_ShowEffects(unit, 0x100, 0);
        }
    }
}

void BattleField_ShowShape(int param_1, unsigned int name, unsigned char param_3)
{
    unsigned int new_var2;
    int *new_var;
    int *piVar1;
    new_var2 = BattleEffect_GetField(0);
    new_var = (int *)new_var2;
    piVar1 = new_var;
    if (piVar1 != (int *)0x0) {
        Model_ShowMesh((Model *)(((*piVar1) + (param_1 * 0x6c0)) + 0x10), (const char *)name, (0, param_3));
    }
    return;
}

void HouguField_ShowShape(int param_1, unsigned int name, unsigned char show)
{
    int *piVar1;

    piVar1 = (int *)BattleEffect_GetField(1);
    if (piVar1 != (int *)0x0) {
        Model_ShowMesh((Model *)(*piVar1 + param_1 * 0x6c0 + 0x10), (const char *)name, show);
    }
    return;
}
