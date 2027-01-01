#ifdef CCC_PORT
#include "subtitles.h"
#endif
#include "game/ref.h"
#include "game/addr.h"
#include "game/new_size.h"
#include "game/unsized.h"
#include "game/battle_effect_paths.h"
#include "game/dispatch.h"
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
#ifdef CCC_PORT
#include "menu_pointer.h"
#endif

extern "C" {
extern int g_FoeFlagMask;
extern char s_pack_0000_btl_vs[], s_battle_Script_camSp_dat[UNSIZED], s_battle_Script_battleSeq_dat[UNSIZED];
}

int BattleCamera_GetMoveRow(BattleUnit *attacker, BattleUnit *target)
{
    int row = 2;
    if (Chara_GetKind(target->actor) == 1)
        row = 0;
    {
        int result = row;
        if (attacker) {
            if (attacker->kind == CHARA_ARCHER || attacker->kind == CHARA_GILGAMESH)
                result = row + 1;
        }
        return result;
    }
}

struct Hud;

inline BattleUnit *At(REF(BattleUnit) * u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

void Battle_SetupTurn(Battle *battle)
{
    Battle_ResetTurn(battle);
    Battle_PickCmds(battle, 1);
    int isAuto = Battle_IsAutoBattle();
    if (isAuto) {
        if (Battle_IsKind2FPair()) {
            for (int i = 0; 6 > i; i++)
                battle->side[0].cmd[i] = BattleCmd_GetMatchup(battle->side[1].cmd[i], 1);
        } else
            Battle_PickCmds(battle, 0);
        Battle_PlaceForTurn(battle);
        if (!battle->turn) {
            BattleHud_OpenCmdPanel(battle->hud, 3, 1, 0, 1);
            while (!Layout_IsMotionStop((Layout *)((Hud *)battle->hud)))
                BattleHud_Update(battle->hud);
        }
        for (int i = 0; i < 4; i++) {
            bool has = At(battle->units, i) != 0;
            if (has) {
                BattleUnit *unit = At(battle->units, i);
                Actor_SetBlinkMode(unit->actor, 2);
            }
        }
    } else {
        Battle_PlaceUnits(battle, 2);
        GameCamera_SetMode(g_Camera, 0xB, 0);
        BattleUnit_Show(*battle->units, 1, 4, 0);
        if (!battle->turn) {
            BattleHud_OpenCmdPanel(battle->hud, 0, 1, 0, 1);
            if (1 == Chara_GetKind(At(battle->units, 1)->actor))
                CharaId_IsSilentServant(At(battle->units, 1)->kind);
        } else
            BattleHud_OpenCmdPanel(battle->hud, 1, 1, 0, 1);
        for (int i = 0; i < 4; i++) {
            bool has = 0 != At(battle->units, i);
            if (has) {
                BattleUnit *unit = At(battle->units, i);
                Actor_SetBlinkMode(unit->actor, 0);
            }
        }
    }
}

typedef struct C C;

typedef struct B B;

void Battle_RunSubScript(Battle *battle, int index)
{
    int *entries;
    Script_PrepareSub((Script *)AS_POINTER(battle->script),
        (entries = (int *)((Script *)AS_POINTER(battle->script))->base + 2)[index]);
}

extern "C" {

extern int g_RollCmdActions[UNSIZED];

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline void AddMp(Battle *battle, int side, int amount)
{
    battle->side[side].mpUsed += amount;
}

inline bool Trig(int v)
{
    return v == 0;
}

int Battle_RollFoeCmd(Battle *battle, int side, int *action, int slot)
{
    int result = 0;
    int used = 0;
    int startsRoll = 0;
    if (Battle_IsCmdRolling(battle)) {
        if (Battle_StepCmdRollTimer(battle)) {
            int foeSide = side == 0;
            int random = 0;
            if (!battle->side[foeSide].used[slot]) {
                int cmd = battle->side[foeSide].cmd[slot];
                if (BattleCmd_IsBreak(cmd)) {
                    used = 1;
                    *action = 1;
                } else if (BattleCmd_IsAttack(cmd)) {
                    used = 1;
                    *action = 3;
                } else if (BattleCmd_IsGuard(cmd)) {
                    used = 1;
                    *action = 2;
                } else if (BattleCmd_IsNone(cmd)) {
                    used = 1;
                    *action = 2;
                } else
                    random = 1;
            } else {
                random = 1;
                used = random;
            }
            if (random) {
                Rng rng;
                unsigned short roll = rng.Next() % 3u;
                *action = g_RollCmdActions[roll];
            }
            if (slot == 5)
                Battle_SetCmdRolling(battle, 0);
            result = 1;
        }
    } else {
#ifdef CCC_PORT
        // The three commands of the dial and its middle, then the words next to it
        MenuPointer_ReportBattleSpot(125.0f, 188.0f, 24.0f, 20.0f, PAD_UP, 1);
        MenuPointer_ReportBattleSpot(94.0f, 233.0f, 20.0f, 20.0f, PAD_LEFT, 1);
        MenuPointer_ReportBattleSpot(155.0f, 233.0f, 20.0f, 20.0f, PAD_RIGHT, 1);
        MenuPointer_ReportBattleSpot(125.0f, 219.0f, 16.0f, 16.0f, PAD_CIRCLE, 0);
        MenuPointer_ReportBattleSpot(42.0f, 198.0f, 42.0f, 9.0f, PAD_SQUARE, 0);
        MenuPointer_ReportBattleSpot(38.0f, 219.0f, 38.0f, 9.0f, PAD_CIRCLE, 0);
        MenuPointer_ReportBattleSpot(28.0f, 255.0f, 26.0f, 10.0f, PAD_L, 0);
        MenuPointer_ReportBattleSpot(77.0f, 255.0f, 22.0f, 10.0f, PAD_R, 0);
#endif
        BattleCmd_ChangeByInput(&battle->side[side].pickedCmd, battle->hud);
        if (Trig(g_Pad.btn[7].pressed)) {
            Battle_SetCmdRolling(battle, (unsigned char)(1));
            Battle_StartCmdRollTimer(battle, 2);
            startsRoll = 1;
        } else if (Trig(g_Pad.btn[9].pressed)) {
            switch (battle->side[side].pickedCmd) {
            case 1:
                result = used = 1;
                *action = 1;
                break;
            case 3:
                result = used = 1;
                *action = 3;
                break;
            case 2:
                result = used = 1;
                *action = 2;
                break;
            default:
                if (*action)
                    result = 1;
                break;
            }
        } else if (Trig(g_Pad.btn[11].pressed)) {
            {
                int cost = (battle->hud->supportFlags & HUD_SUPPORT_OPEN) ^ 1;
                bool on = cost != 0;
                BattleHud_OpenSupport(battle->hud, on);
            }
            battle->side[side].pickedCmd = 0;
            Pad_Clear((PadRepeat *)((Pad *)&g_Pad));
            Play(0, true);
        }
    }
    if (result)
        Play(3, true);
    else if (startsRoll)
        Play(3, true);
    if (used) {
        int cost = Battle_GetCmdMpCost(battle, side, slot);
        AddMp(g_Battle, side, -cost);
        if (BattleCmd_IsHougu(battle->side[side].cmd[slot])) {
            if (battle->side[0].houguCount > 0)
                battle->side[0].houguCount--;
        }
    }
    return result;
}
}

inline BattleUnit *Get(REF(BattleUnit) * v, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return v[i];
}

int Battle_HasDeadUnit(Battle *battle)
{
    int r = 0;
    for (int i = 0; i < 4; i++) {
        int has = Get(((REF(BattleUnit) *)&battle->units), i) != 0;
        if (has) {
            BattleUnit *GetValue = Get(((REF(BattleUnit) *)&battle->units), i);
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
        REF(BattleUnit) *slots = battle->units;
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

void Battle_RequestVsPack(BattleEffectLoader *loader)
{
    BattleEffectPaths_SetVs(&loader->paths, s_pack_0000_btl_vs);
    Pak_Request((const char *)BattleEffectPaths_GetVsPath(&loader->paths), 0, -1, 0, 0);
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
    unsigned char battleSuspendRequested = g_BattleSuspendRequested, resumeRequested = g_BattleResumeRequested;
    g_BattleSuspendRequested = 0;
    g_BattleResumeRequested = 0;
    void *battle = Battle_Get();
    if (battle) {
        if (resumeRequested)
            Battle_OnResume((Battle *)battle);
        else if (battleSuspendRequested || g_BattleSuspended)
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
        REF(BattleUnit) pair[2];
        int i;
        for (i = 0; i < 2; i++)
            pair[i] = Battle_UnitAt(battle->units, i);
        if (pair[0] && pair[1] && pair[0]->kind == 0x2F && pair[1]->kind == 0x2F)
            return 1;
    }
    return 0;
}

int Battle_ShowsTurnLimit(void)
{
    Battle *battle = Battle_Get();
    if (battle == 0) {
        return 0;
    }
    if (battle->turnLimit <= 0) {
        return 0;
    }
    int isAutoBattle = Battle_IsAutoBattle();
    if (isAutoBattle != 0) {
        return 0;
    }
    return 1;
}

bool Battle_IsFoeFlagged(void)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    REF(BattleUnit) *units = battle->units;
    BattleUnit *unit = units[1];
    if (!unit)
        return 0;
    int type = BattleUnit_GetCharaKind(unit);
    if (type == 1) {
        ServantParam servant;
        ServantParam_Ctor(&servant);
        if (ServantParam_Copy(&servant, BattleUnit_GetCharaId(unit), -1)) {
            if (servant.rewardFlags & g_FoeFlagMask)
                return 1;
        }
    } else if (type == 2) {
        EnemyParam enemy;
        if (EnemyParam_Copy(&enemy, BattleUnit_GetCharaId(unit), 1)) {
            if (enemy.flags & g_FoeFlagMask)
                return 1;
        }
    }
    return 0;
}

int Battle_TestFlags(int flags)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    return (battle->stateFlags & flags) != 0;
}

BattleHud *Battle_GetHud(void)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    return battle->hud;
}

BattleUnit *Battle_GetPlayerUnit(int unused)
{
    Battle *battle = Battle_Get();
    if (battle) {
        REF(BattleUnit) *units = battle->units;
        return units[0];
    }
    return 0;
}

bool Battle_New(BattleParam *battleParam)
{
    if (!g_Battle) {
        Battle_NewStub();
        Battle *r = 0;
        Battle *battle = (Battle *)Mem_New(sizeof(Battle));
        if (battle) {
            Battle_Ctor(battle, (Addr)battleParam);
            r = battle;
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
    ORIGINAL_CTOR(NewScript, (), (void *), (self), Script_Init);
};

struct Hud {
    char d[0xAF0];
    ORIGINAL_CTOR(Hud, (), (void *), (self), BattleHud_Init);
};

struct X18 {
    char d[0x18];
    ORIGINAL_CTOR(X18, (), (void *), (self), BattleFade_Ctor);
};

struct Sub {
    int a, b, c;
};

struct EnterB {
    char p[0xE0];
    REF(Script) script;
    char q[0x360 - 0xE4];
    REF(void) camera;
    char r[0x3E0 - 0x364];
    REF(Hud) hud;
    Sub sub[2];
    char s[0x404 - 0x3FC];
    int startVoice;
};

GLOBAL_INLINE void *operator new(NewSize size)
{
    return Mem_New(size);
}

void Battle_Enter(Battle *battle)
{
#ifdef CCC_PORT
    Subtitles_SetBattle(1);
#endif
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
    battle->startVoice = -1;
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

int Battle_BeginPhase2(Battle *battle, int arg)
{
    int result = 0;
    int phaseArg = arg & 0xFF;
    battle->phase = 2;
    g_BattlePhase2Arg = phaseArg;
    return result;
}

int Battle_BeginPhase3(Battle *battle)
{
    int result = 0;
    battle->phase = 3;
    return result;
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
        REF(BattleUnit) *slot = battle->units;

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

    REF(BattleUnit) *units = battle->units;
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
    REF(BattleUnit) *units = battle->units;
    return units[1]->kind == CHARA_BB && battle->turn == 10;
}

void Battle_ResetToStart(Battle *battle)
{
    BattleUnit *side = ((BattleUnit *)battle->units);
    BattleUnit_SetState((BattleUnit *)side->actor, 0, 0);
    BattleUnit_SetState(side->foe, 0, 0);
    BattleUnit_Show((BattleUnit *)side->actor, 0, 3, 0);
    BattleUnit_Show((BattleUnit *)side->actor, 1, 2, 0);
    BattleUnit_Show((BattleUnit *)side->actor, 0, 0, 0);
    Battle_GetBasePositions(battle, 2, &g_BattleBasePositions[0], &g_BattleBasePositions[1]);
    Battle_PlaceUnits(battle, 2);
}

inline bool HasReturnRun(int kind)
{
    if (kind == CHARA_SABER || kind == CHARA_ARCHER || kind == CHARA_CASTER || kind == CHARA_GILGAMESH ||
        kind == CHARA_ELIZABETH_PARTNER)
        return true;
    return false;
}

extern "C" int Battle_SetReturnSpeed(Battle *battle)
{
    REF(BattleUnit) *units = battle->units;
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

void Battle_Finish(Battle *battle)
{
    Battle_DecideResult(battle);
    Battle_RunSubScript(battle, 6);
}

int Battle_TakeNextShot(Battle *battle)
{
    int shot = battle->forcedShot;
    battle->forcedShot = -1;
    return shot;
}

void Battle_Exit(Battle *battle, int flag)
{
#ifdef CCC_PORT
    Subtitles_SetBattle(0);
#endif
    if (battle) {
        *(REF(void) *)((char *)battle + 0x44) = Battle_vtable;
        Battle_Cleanup(battle);
        BattleEffect_Close();
        Battle_ReleaseMemory();
        Battle_ClearGlobal();
        Task_Dtor(battle, 0);
        if (flag & 1)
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
    Battle_OpenEffects((Addr)battle);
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
        BattleFade_Dtor(g_BattleFadeEffect, 3);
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
        Script_Dtor((Script *)AS_POINTER(battle->script), 3);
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
            Sound_PlayVoice(g_Sound, battle->savedTrack, 0, play, 30, 127);
        }
    } else {
        Sound_StopVoice(g_Sound, 0, 0);
        CharaData_FreeAll();
    }
}

void Battle_LoadStub(Battle *battle)
{
}

void Battle_CleanupStub(Battle *battle)
{
}

void Battle_ResetTurn(Battle *battle)
{
    Battle_ResetCmds(battle);
    BattleHud *hud = Battle_GetHud();
    if (!hud)
        return;
    hud->logLevel = 1;
    hud->logFrame = 0;
    hud->logId = 0;
    BattleHud_ShowTurnCount(hud);
    hud->logLevel = -1;
    hud->logFrame = 0;
    hud->logId = -1;
}

struct Units {
    REF(BattleUnit) u[4];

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
    int revivedSide;
    int downCount = 0;
    bool rankUp = 0;
    Units *unitsPtr = ((Units *)battle->units);
    int i = 0;
    Units &units = *unitsPtr;
    while (1 >= i) {
        if (Battle_CheckUnitDown(battle, i, quick)) {
            downCount++;
            if (!quick && i == 1 && 1 == downCount) {
                unit = units.At(i);
                int killCount = EnemyId_GetKillCount(unit->kind);
                if (killCount != -1) {
                    BattleUnit *unit = units.At(i);
                    if (unit) {
                        rankUp = EnemyId_GetRank(BattleUnit_GetCharaId(unit), unit->kind) <
                                 (EnemyId_GetRankForKills(BattleUnit_GetCharaId(unit), killCount + 1));
                    }
                }
            }
        }
        i++;
    }
    if (!quick) {
        revivedSide = -1;
        if (battle->revived[0] && battle->revived[1]) {
        } else if (battle->revived[0] && downCount == 1) {
            revivedSide = 0;
            units.u[0]->downed = 1;
        } else if (battle->revived[1] && downCount == 1) {
            revivedSide = 1;
            units.u[1]->downed = 1;
        } else if (2 <= downCount) {
            BattleUnit_StartAction(units.u[1], 0);
            units.u[1]->downed = 1;
        }
        if (revivedSide != -1 && (revivedSide == 0 || revivedSide == 1)) {
            BattleUnit *unit = units.At(revivedSide);
            int hp = Chara_GetMaxHp(unit->actor);
            hp = (int)((hp * battle->reviveHpPercent[revivedSide]) / 100.0f);
            Chara_SetHp(unit->actor, hp);
        }
    }
    bool anyDown = downCount > 0;
    if (!quick && anyDown) {
        battle->resultFlags |= BATTLE_SIDE_IS_DOWN;
        if (rankUp) {
            BattleHud_SetHelpText(battle->hud, 0, 0);
            BattleHud_HideLog(battle->hud);
            Se(0x4C, 1);
        }
    }
    return anyDown;
}

void Battle_DecideResult(Battle *battle)
{
    unsigned int flags = battle->resultFlags;
    if (flags & BATTLE_SIDE_IS_DOWN) {
        REF(void) *units = (REF(void) *)battle->units;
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
    REF(BattleUnit) *units = battle->units;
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
extern Row g_BattleCameraPresets[UNSIZED];
}

static inline void SetupSlotCharacters(Battle *battle, bool &usesPreset)
{
    if (battle->battleId == -1) {
        usesPreset = 0;
        for (int slot = 0; slot < 4; slot++) {
            if (slot == 0) {
                if (battle->slotIds[slot] == CHARA_GILGAMESH) {
                    switch (battle->costumes[slot]) {
                    case 2:
                        battle->paramOffsets[slot] = 1;
                        break;
                    case 4:
                        battle->paramOffsets[slot] = 2;
                        break;
                    case 3:
                        battle->paramOffsets[slot] = 3;
                        break;
                    }
                } else {
                    switch (battle->costumes[slot]) {
                    case 1:
                        battle->paramOffsets[slot] = 1;
                        break;
                    case 2:
                        battle->paramOffsets[slot] = 2;
                        break;
                    case 3:
                        battle->paramOffsets[slot] = 4;
                        break;
                    case 4:
                        battle->paramOffsets[slot] = 3;
                        break;
                    }
                }
            }
            int charaId = -1;
            if (battle->paramIds[slot] != -1)
                charaId = CharaParam_GetId(battle->paramIds[slot] + battle->paramOffsets[slot]);
            battle->slotIds[slot] = charaId;
        }
    } else
        usesPreset = 1;
}

Battle *Battle_Ctor(Battle *battle, Addr arg)
{
    Task_Ctor(battle, 0);
    *(REF(void) *)((char *)battle + 0x44) = Battle_vtable;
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

inline bool HasUnit(REF(BattleUnit) * u, int i)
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

inline int NormalVsType(Battle *battle, int foeKind, Actor *actor)
{
    int type;
    if (foeKind == 0x21)
        type = 0;
    else if (foeKind == 0x2D || foeKind == 0x15)
        type = 10;
    else if (foeKind == 0x18 || foeKind == 0x20 || foeKind == 0x22 || foeKind == 0x23 || foeKind == 0x25 ||
             foeKind == 0x2A || foeKind == 0x2B || foeKind == 0x2C || foeKind == 0x2E || foeKind == 0x1F)
        type = Nine(battle);
    else
        type = Rest(battle, foeKind, actor);
    return type;
}

inline int TypeVsFoe(Battle *battle, int foeKind, Actor *actor)
{
    int type;
    if (foeKind == 0x2F)
        type = 4;
    else if (foeKind == 0x19)
        type = 2;
    else if (foeKind == 0x18 && actor->charaId == 0x67)
        type = 4;
    else
        type = NormalVsType(battle, foeKind, actor);
    return type;
}

inline int BossVsType(int foeKind)
{
    int type = 2;
    if (foeKind == 0x5C || foeKind == 0x5D || foeKind == 0x5E || foeKind == 0x5F || foeKind == 0x60)
        type = 3;
    return type;
}

inline int TypeForPair(Battle *battle, int *kinds, Actor *actor)
{
    int foe = kinds[2];
    if ((foe == 2 && kinds[3] == 3) || (kinds[3] == 2 && foe == 3))
        return 6;
    if (kinds[0] == CHARA_GAWAIN && kinds[1] == CHARA_BB_MOONCANCER && foe == 0xB)
        return 6;
    if (kinds[0] == 0x2F || kinds[1] == 0x2F)
        return 1;
    return TypeVsFoe(battle, kinds[1], actor);
}

int Battle_GetVsType(Battle *battle)
{
    int kinds[4];
    REF(BattleUnit) *units = battle->units;
    BattleUnit *other;
    int kind;
    for (int i = 0; i < 4; i++) {
        kind = -1;
        if (HasUnit(units, i)) {
            other = At(units, i);
            kind = other->kind;
        }
        kinds[i] = kind;
    }
    BattleUnit *unit = units[0];
    BattleUnit *foe = units[1];
    int ownCharaKind = -1;
    if (unit)
        ownCharaKind = Chara_GetKind(unit->actor);
    Actor *actor = 0;
    int foeCharaKind = -1;
    if (foe) {
        actor = foe->actor;
        foeCharaKind = Chara_GetKind(actor);
    }
    int type;
    if (!unit)
        type = 2;
    else if (ownCharaKind == 1 && foeCharaKind == 1)
        type = TypeForPair(battle, kinds, actor);
    else
        type = BossVsType(kinds[1]);
    return type;
}

inline void Kill(BattleUnit *unit)
{
    List_ClearNoFail_0899F058((ListHead *)&unit->shotEvents);
    List_ClearNoFail_0899F0B8((ListHead *)&unit->shakeEvents);
    List_ClearNoFail_0899F178((ListHead *)&unit->freezeEvents);
    List_ClearNoFail_0899F298((ListHead *)&unit->rollEvents);
    List_ClearNoFail_0899F2F8((ListHead *)&unit->fovEvents);
    List_ClearNoFail_0899F358((ListHead *)&unit->nearEvents);
    List_ClearNoFail_0899F3B8((ListHead *)&unit->farEvents);
    List_ClearNoFail_0899F5F8((ListHead *)&unit->fieldEvents);
    List_ClearNoFail_0899F658((ListHead *)&unit->screenFadeEvents);
    List_ClearNoFail_0899F6B8((ListHead *)&unit->holdEvents);
    List_ClearNoFail_0899F7D8((ListHead *)&unit->actionVoiceEvents);
    List_ClearNoFail_0899F598((ListHead *)&unit->damageNumberEvents);
    List_ClearNoFail_0899F238((ListHead *)&unit->effectEvents);
    List_ClearNoFail_0899F898((ListHead *)&unit->zoomEvents);
    List_ClearNoFail_0899F8F8((ListHead *)&unit->shiftEvents);
    List_ClearNoFail_0899F958((ListHead *)&unit->bloomEvents);
    List_ClearNoFail_0899F9B8((ListHead *)&unit->textEvents);
    List_ClearNoFail_0899FA18((ListHead *)&unit->propShowEvents);
}

struct Step {
    REF(REF(BattleUnit) const) p;
    int i;

    Step(REF(BattleUnit) const *a, int b) : i(b) { p = a; }
};

inline void KillAll(Battle *battle)
{
    int i;
    BattleUnit *unit;
    unsigned h;
    int in;
    REF(BattleUnit) const *p;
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

FORCE_INLINE void FreezeAndStopUnits(Battle *battle, const BattleCameraView &view)
{
    if (view.freezeFrames > 0) {
        battle->freezeFrames = view.freezeFrames;
        battle->timeFlags |= BATTLE_TIME_FROZEN;
    }
    {
        int i;
        BattleUnit *unit;
        unsigned exists;
        int inRange;
        REF(BattleUnit) const *p;
        i = 0;
        inRange = 1;
        unit = battle->unitArray.u[0];
        exists = unit != 0;
        p = battle->unitArray.u;
        do {
            if (i < 0 || !inRange)
                unit = 0;
            else
                unit = *p;
            exists = unit != 0;
            if (exists) {
                BattleUnit *cur = ((i < 0 || !inRange) ? 0 : *p);
                Step st(p, i);
                BattleUnit *unit = cur;
                Kill(unit);
                p = st.p;
                i = st.i;
            }
            i++;
            inRange = i < 4;
            p++;
        } while (inRange);
    }
}

FORCE_INLINE void UpdateRunningBattle(Battle *battle, Addr fieldSlot)
{
    Script_Update((Script *)AS_POINTER(battle->script), 1);
    if (fieldSlot != 3) {
        Addr field = BattleEffect_GetField(fieldSlot);
        if (field)
            FieldMap_Update((FieldMapView *)field);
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
    bool bothHit = false;
    if (battle->endFlags & BATTLE_ENDS_EVEN) {
        if (battle->endDelay <= 0) {
            BattleHud_ShowEven(battle->hud);
            battle->endFlags = 0;
            BattleCameraView view = g_Battle->camera->evenView;
            GameCamera_StartKeyMove1((Addr)g_Camera, 0);
            if (view.freezeFrames > 0) {
                battle->freezeFrames = view.freezeFrames;
                battle->timeFlags |= BATTLE_TIME_FROZEN;
            }
            KillAll(battle);
        } else
            battle->endDelay--;
    } else if (battle->endFlags & BATTLE_ENDS_BOTH_HIT) {
        if (battle->endDelay <= 0) {
            BattleHud_ShowEven(battle->hud);
            battle->endFlags = 0;
            BattleCameraView view = g_Battle->camera->finishView;
            GameCamera_StartKeyMove0((Addr)g_Camera, 0);
            FreezeAndStopUnits(battle, view);
            bothHit = 1;
        } else
            battle->endDelay--;
    }
    GameCamera_UpdateIfDirty(g_Camera);
    if (bothHit)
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
        BattleEffect_Open((Addr)&battle->battleId);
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
        bool isPaused = false;
        if (battle->timeFlags & BATTLE_TIME_FROZEN) {
            if (--battle->freezeFrames < 0) {
                battle->timeFlags &= ~BATTLE_TIME_FROZEN;
                battle->f358 = 0;
            }
            isPaused = 1;
        } else if (battle->timeFlags & BATTLE_TIME_SLOW) {
            int slowFrames = --battle->slowFrames;
            if (slowFrames < 0)
                battle->timeFlags &= ~BATTLE_TIME_SLOW;
            else if (slowFrames % battle->slowRate)
                isPaused = 1;
        }
        if (battle->stateFlags & BATTLE_STEP_HOUGU_FIELD_END)
            Battle_EndHouguField(battle);
        BattleFade_Update(g_BattleFadeEffect);
        Addr fieldSlot = BattleEffect_GetFieldSlot();
        if (isPaused) {
            if (!((unsigned char *)battle)[0x34] && fieldSlot != 3 && !Game_IsCatchUpStep()) {
                fieldSlot = BattleEffect_GetField(fieldSlot);
                if (fieldSlot)
                    FieldMap_Draw((FieldMap *)fieldSlot);
            }
            return;
        }
        UpdateRunningBattle(battle, fieldSlot);
        if (!((unsigned char *)battle)[0x34] && fieldSlot != 3 && !Game_IsCatchUpStep()) {
            fieldSlot = BattleEffect_GetField(fieldSlot);
            if (fieldSlot)
                FieldMap_Draw((FieldMap *)fieldSlot);
        }
        for (int i = 0; i < 4; i++)
            if (battle->unitArray.Has(i))
                BattleUnit_Update(battle->unitArray.At(i));
        break;
    }
    }
}

inline BattleSideCopy *SideAt(Battle *battle, int index)
{
    BattleSideCopy *side = ((BattleSideCopy *)&battle->side);
    return side + index;
}

inline BattleSideCopy GetSide(Battle *battle, int i)
{
    if (i >= 0 && i < 2)
        return *SideAt(battle, i);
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

inline bool HasUnit(const Battle *self, int m)
{
    return (self->flags & m) != 0;
}

struct Un : BattleUnit {
    Un(int i) { BattleUnit_Ctor(this, i); }

    void *operator new(NewSize n) { return Mem_New(n); }
};

inline int ClampChargeLevel(int level)
{
    int result = 0;
    bool negative = level < 0;
    if (!negative) {
        result = 6;
        if (!(result < level))
            result = level;
    }
    return result;
}

inline void Heal(Actor *actor)
{
    Chara_SetHp(actor, Chara_GetMaxHp(actor));
    Chara_SetMp(actor, Chara_GetMaxMp(actor));
}

static inline void HealUnitsAtStart(Battle *battle)
{
    if (battle->flags & 8) {
        for (int i = 0; i < 4; i++) {
            int has = battle->unitArray.At(i) != 0;
            if (has) {
                BattleUnit *unit;
                unit = battle->unitArray.At(i);
                Heal(unit->actor);
            }
        }
    } else if (battle->flags & (BATTLE_FROM_FIELD | BATTLE_FROM_EVENT)) {
        if (Flag_Get(0x14B8))
            for (int i = 0; i < 4; i++)
                if (i != 0 && i != 2) {
                    BattleUnit *unit = battle->unitArray.At(i);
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
        view->effect = (Addr)EffectSystem_Create(0x22C300B, 1);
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

FORCE_INLINE BattleUnit *ChargeAtStart(Battle *battle, int i, BattleUnit *unit)
{
    if (i == 0) {
        if ((unit = battle->unitArray.At(i), unit->kind) == CHARA_ARCHER) {
            bool noFlag = 0;
            for (int j = 0; j < 6; j++) {
                unit = battle->unitArray.At(i);
                int skill = Chara_GetExtraSkill(unit->actor, j, noFlag);
                if (SkillData_Get0E(skill) == 0x1B && SkillData_Get12(skill) == 0x2D) {
                    BattleUnit *unit = battle->unitArray.At(i);
                    if (unit->chargeLevel < 0xA) {
                        unit->chargeLevel++;
                        unit->chargeLevel = ClampChargeLevel(unit->chargeLevel);
                    }
                }
            }
        } else if ((unit = battle->unitArray.At(i), unit->kind) == CHARA_SABER) {
            bool noFlag = 0;
            for (int j = 0; j < 6; j++) {
                unit = battle->unitArray.At(i);
                int skill = Chara_GetExtraSkill(unit->actor, j, noFlag);
                if (SkillData_Get0E(skill) == 0x1B && SkillData_Get12(skill) == 0x30) {
                    unit = battle->unitArray.At(i);
                    unit->chainRateBonus = SkillData_Get10(skill);
                }
            }
        }
    }
    return unit;
}

int Battle_Load(Battle *battle)
{
    int result = 0;
    g_GameState.flags |= GAME_DUNGEON;
    bool q = HasUnit(battle, 0x10), p = (battle->flags & 8) != 0;
    BattleEffect_SetFieldSlot(0);
    BattleEffect_SetBaseFieldSlot(0);
    FieldMap *map = (FieldMap *)BattleEffect_GetField(0);
    if (map)
        FieldMap_Load(map, battle->battleArea, q, p);
    bool hasParam[4];
    int houguFields[2];
    Vec3WA pos[4];
    houguFields[0] = -1;
    houguFields[1] = -1;
    int houguFieldCount = 0;
    for (int i = 0; i < 4; i++) {
        if (battle->slotIds[i] != -1) {
            battle->unitArray.u[i] = new Un(i);
            int param = battle->unitParams[i];
            hasParam[i] = param != 0;
            BattleUnit_Load(battle->unitArray.At(i), battle->slotIds[i], battle->paramIds[i] + battle->paramOffsets[i],
                param, -1, battle->costumes[i], battle->modelVariants[i]);
            if (battle->slotIds[i] == CHARA_SABER)
                houguFields[houguFieldCount++] = 0xAA;
            else if (battle->slotIds[i] == CHARA_ARCHER)
                houguFields[houguFieldCount++] = 0xAB;
            else if (battle->slotIds[i] == CHARA_CASTER)
                houguFields[houguFieldCount++] = 0xAC;
            else if (battle->slotIds[i] == CHARA_GILGAMESH)
                houguFields[houguFieldCount++] = 0xAD;
            else if (battle->slotIds[i] == CHARA_ARCHER_3)
                houguFields[houguFieldCount++] = 0xAE;
            else if (battle->slotIds[i] == CHARA_CASTER_3)
                houguFields[houguFieldCount++] = 0xAF;
        } else
            battle->unitArray.u[i] = 0;
    }
    BattleEffect_SetHouguFieldIds(houguFields, houguFieldCount);
    Battle_LoadStub(battle);
    Battle_GetUnitPositions(battle, 3, (UnitPosition *)pos);
    FieldMap *field = (FieldMap *)BattleEffect_GetField(0);
    for (int i = 0; i < 4; i++) {
        int present = battle->unitArray.At(i) != 0;
        if (present) {
            BattleUnit *unit;
            if (field) {
                unit = battle->unitArray.At(i);
                unit->fieldLink = (Addr)field->extraFile;
            }
            unit = battle->unitArray.At(i);
            unit->position = pos[i];
            BattleUnit_Update(battle->unitArray.At(i));
            if (i == 0 || i == 2) {
                unit = battle->unitArray.At(i);
                unit->foeIndex = 1;
                BattleUnit_SetFoe(unit, 1);
            } else {
                unit = battle->unitArray.At(i);
                unit->foeIndex = 0;
                BattleUnit_SetFoe(unit, 0);
            }
            if (i == 0) {
                BattleUnit_SetMaster(battle->unitArray.At(i), 2);
                if (battle->unitArray.At(2)) {
                    Addr leader = (Addr)battle->unitArray.At(2)->actor;
                    unit = battle->unitArray.At(i);
                    unit->actor->leader = (Actor *)leader;
                }
            } else if (i == 1) {
                BattleUnit_SetMaster(battle->unitArray.At(i), 3);
                if (battle->unitArray.At(3)) {
                    Addr leader = (Addr)battle->unitArray.At(3)->actor;
                    unit = battle->unitArray.At(i);
                    unit->actor->leader = (Actor *)leader;
                }
            }
            if (i == 2)
                BattleUnit_SetServant(battle->unitArray.At(i), 0);
            else if (i == 3)
                BattleUnit_SetServant(battle->unitArray.At(i), 1);
            if (!hasParam[i]) {
                unit = battle->unitArray.At(i);
                Chara_FillMp(unit->actor, 1, 1);
            }
            unit = ChargeAtStart(battle, i, unit);
            if (i == 1) {
                if ((unit = battle->unitArray.At(i), unit->kind) == CHARA_BB ||
                    (unit = battle->unitArray.At(i), unit->kind) == CHARA_KIARA)
                    battle->forcedShot = 1;
                if ((unit = battle->unitArray.At(i), unit->actor)->charaId == 0x55 ||
                    (unit = battle->unitArray.At(i), unit->actor)->charaId == 0x56)
                    BattleUnit_TryAddEffect(battle->unitArray.At(i), 0x22, 0xFF, 0, 3, 0, 0, 0, 0);
            }
        }
    }
    ApplyStartFlags(battle);
    return result;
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

static inline void ScaleExpByLevel(int bonusPercent, int level, int foeLevel, int base, int &exp)
{
    if (level < 0x63) {
        int lead = level - foeLevel;
        if (lead <= 0)
            exp = base;
        else if (lead < 6) {
            exp = base;
            for (int i = 0; i < lead; i++)
                exp = (int)(float)exp;
        } else
            exp = (int)(float)base;
        exp = (int)((float)(exp * (bonusPercent + 100)) / 100.0f);
    }
}

static inline void FillBattleResult(
    Battle *battle, BattleResultInfo &info, BattleUnitArray &units, int level, int dropCount, int kind, int enemyIndex)
{
    for (int i = 0; i < 4; i++) {
        BattleUnit *unit = units.At(i);
        if (unit)
            unit->AddDamage(unit->turnDamage);
    }
    int grade;
    if (battle->perfectFlags & BATTLE_IS_PERFECT) {
        if (units.u[1]->kind != 0x2F)
            Var_AddClamp(VAR_PERFECT_WINS, 1, 0, 9999999);
        grade = 0;
    } else {
        if (Chara_GetHpPercent(units.u[0]->actor) <= 30.0f)
            grade = 2;
        else
            grade = 1;
    }
    if (EnemyId_IsGroup6FMember(units.u[1]->GetKind()))
        Var_AddClamp(0x26, 1, 0, 9999999);
    if (enemyIndex != -1)
        Var_AddClamp(0x2A, 1, 0, 9999999);
    Var_AddClamp(0x28, units.u[0]->totalDamage, 0, 9999999);
    Var_AddClamp(0x2E, units.u[1]->totalDamage, 0, 9999999);
    if (Chara_GetKind(units.u[1]->actor) != 1 || CharaId_IsSilentServant(units.u[1]->kind)) {
        if (grade == 0)
            BattleUnit_PlayVoice(units.u[0], 0x19, 0);
        else if (grade == 1)
            BattleUnit_PlayVoice(units.u[0], 0x1A, 0);
        else if (grade == 2)
            BattleUnit_PlayVoice(units.u[0], 0x1B, 0);
    }
    info.level = level;
    info.exp = battle->rewardExp;
    info.money = battle->rewardMoney;
    info.dropCategory = battle->dropCategory;
    info.dropItem = battle->dropItem;
    info.dropCount = dropCount;
    info.kind = kind;
    BattleHud_StartResult(battle->hud, info);
}

static inline int GetResultRow(BattleUnit *const &unit)
{
    int row = 0;
    if (unit->GetKind() == CHARA_SABER)
        row = 0;
    else if (unit->GetKind() == CHARA_ARCHER)
        row = 1;
    else if (unit->GetKind() == CHARA_CASTER)
        row = 2;
    else
        row = 3;
    return row;
}

void Battle_StartResult(Battle *battle)
{
    BattleResultInfo info;
    int mpRate, mpGain;
    battle->phase = 8;
    BattleHud_SetHelpText(battle->hud, 0, 0);
    ScreenFx_SetFilterOn(0);
    if (!battle->outcome) {
        int expBonus, moneyBonus, dropBonus;
        dropBonus = 0;
        expBonus = 0;
        moneyBonus = 0;
        BattleUnitArray &unitArray = battle->unitArray;
        if (unitArray.u[0]->GetKind() == CHARA_SABER || unitArray.u[0]->GetKind() == CHARA_CASTER ||
            unitArray.u[0]->GetKind() == CHARA_ARCHER || unitArray.u[0]->GetKind() == CHARA_GILGAMESH) {
            bool unused = 0;
            for (int i = 0; i < 6; i++) {
                int extraSkill = Chara_GetExtraSkill(unitArray.u[0]->actor, i, unused);
                if (SkillData_Get0E(extraSkill) == 0x1A) {
                    if (SkillData_Get12(extraSkill) == 0x29)
                        dropBonus = SkillData_Get10(extraSkill);
                    else if (SkillData_Get12(extraSkill) == 0x2C) {
                        int p = SkillData_Get10(extraSkill);
                        int h = Chara_GetMaxMp(unitArray.u[0]->actor);
                        h = (int)((float)(h * p) / 100.0f);
                        Chara_AddMp(unitArray.u[0]->actor, h);
                    } else if (SkillData_Get12(extraSkill) == 0x2B) {
                        int p = SkillData_Get10(extraSkill);
                        int h = Chara_GetMaxHp(unitArray.u[0]->actor);
                        h = (int)((float)(h * p) / 100.0f);
                        Chara_AddHp(unitArray.u[0]->actor, h);
                    } else if (SkillData_Get12(extraSkill) == 0x28)
                        moneyBonus = SkillData_Get10(extraSkill);
                    else if (SkillData_Get12(extraSkill) == 0x2A)
                        expBonus = SkillData_Get10(extraSkill);
                }
            }
        }
        int level = 1, foeLevel;
        if (unitArray.u[2])
            level = Chara_GetLevel(unitArray.u[2]->actor);
        if (unitArray.u[3])
            foeLevel = Chara_GetLevel(unitArray.u[3]->actor);
        else
            foeLevel = Chara_GetLevel(unitArray.u[1]->actor);
        int dropCount = 0;
        if (unitArray.u[2]) {
            mpRate = 0;
            mpGain = 0;
            Master_GetEquipMpEffects(unitArray.u[2]->actor, &mpRate, &mpGain, 0);
            dropCount = unitArray.u[2]->kind == 1;
        }
        int resultRow = GetResultRow(unitArray.u[0]);
        BattleUnit *foe = unitArray.u[1];
        int exp = Chara_GetExp(foe->actor);
        int rewardExp = 0;
        ScaleExpByLevel(expBonus, level, foeLevel, exp, rewardExp);
        rewardExp = Max(rewardExp, 0);
        battle->rewardExp = rewardExp;
        battle->rewardExp = Clamp(battle->rewardExp, 0, 99999);
        int money = (int)((float)(Chara_GetMoney(unitArray.u[1]->actor) * 100) / 100.0f);
        if (!Save_GetDifficulty())
            money = (int)((float)money * 125.0f / 100.0f);
        if (moneyBonus > 0)
            money = (int)((float)money * ((float)(moneyBonus + 100) / 100.0f));
        battle->rewardMoney = money;
        int dropRate = Chara_GetDropRate(unitArray.u[1]->actor);
        int luck = Chara_GetLuck(unitArray.u[0]->actor);
        float difficulty;
        if (!Save_GetDifficulty())
            difficulty = 1.25f;
        else
            difficulty = 1.0f;
        int x;
        {
            int y = (int)((float)(dropRate * (luck + 0xFF)) / 255.0f * (float)(dropBonus + 100) / 100.0f * difficulty);
            x = Clamp(y, 0, 100);
        }
        {
            Rng rng;
            if (x >= RollPercent(rng)) {
                float rareRate = (float)Chara_GetRareDropRate(unitArray.u[1]->actor) / 255.0f;
                int isRare = (int)(rareRate * 100.0f) >= RollPercent(rng);
                int dropKind = Chara_GetDropKind(unitArray.u[1]->actor, isRare);
                int dropId = Clamp(Chara_GetDropId(unitArray.u[1]->actor, isRare), 0, 5);
                battle->dropCategory = dropKind;
                battle->dropItem = dropId;
                battle->dropCount = 1;
                if (battle->dropCategory != -1 && battle->dropItem != -1 && battle->dropCount > 0)
                    Inventory_Add(battle->dropCategory, battle->dropItem, battle->dropCount);
            }
        }
        int index = EnemyId_GetIndex(unitArray.u[1]->kind);
        if (index != -1) {
            g_Save.enemyKills[index]++;
            g_Save.enemyKills[index] = Clamp(g_Save.enemyKills[index], 0, 255);
        }
        FillBattleResult(battle, info, unitArray, level, dropCount, resultRow, index);
    }
}

void Battle_StartFromField(Actor *actor, Actor *actor2, int side, int kind, int flags, int turnLimit, float angle)
{
    Field_StartBattle((Addr)actor, (Addr)actor2, side, kind, angle);
    BattleStart_SetFlags(flags);
    BattleStart_SetParam(turnLimit);
    GameState_Set(0);
    BattleParam param = Field_GetBattleParam();
    Battle_New(&param);
}

struct EventActor {
    char pad00[0x1C04];
    VTABLE
    VIRTUAL(1, void, Refresh, (), (void *), (self));
    VIRTUAL(2, void, Draw, (), (void *), (self));
};

struct DrawCommand {
    int op;
    REF_FUNCTION(void, callback, (Addr));
    int actor;
};

void BattleEvent_UpdateDisplay(BattleUnit *unit, bool submit)
{
    if (unit->actor && unit->visible) {
        BattleUnit_ShowEffects(unit, 4, 1);
        ((EventActor *)unit->actor)->Draw();
        if (submit && BattleUnit_HasShadow(unit->state, unit->kind)) {
            RenderQueue_Select(1);
            Addr actor = (Addr)unit->actor;
            DrawCommand *cmd = (DrawCommand *)*g_RenderQueue;
            cmd->op = 27;
            cmd->callback = (void (*)(Addr))BattleUnit_DrawShadow;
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
            BattleProp_Draw((BattleProp *)AS_POINTER(unit->prop));
        } else {
            BattleUnit_ShowEffects(unit, 0x100, 0);
        }
    }
}

void BattleField_ShowShape(int index, const char *name, unsigned char show)
{
    FieldMap *field = (FieldMap *)BattleEffect_GetField(0);
    if (field)
        Model_ShowMesh((Model *)AS_POINTER(*(int *)field + index * 0x6C0 + 0x10), name, show);
}

void HouguField_ShowShape(int index, const char *name, unsigned char show)
{
    FieldMap *field = (FieldMap *)BattleEffect_GetField(1);
    if (field)
        Model_ShowMesh((Model *)AS_POINTER(*(int *)field + index * 0x6C0 + 0x10), name, show);
}
