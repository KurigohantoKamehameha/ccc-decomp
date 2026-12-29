#include "game/actor_funcs.h"
#include "game/battle.h"
#include "game/battle_bgm_funcs.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_fade_funcs.h"
#include "game/battle_fade_globals.h"
#include "game/battle_funcs.h"
#include "game/battle_globals.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_movement.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_sound_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/look_at_funcs.h"
#include "game/render_task_funcs.h"
#include "game/rng.h"
#include "game/screen_break_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_flags.h"
#include "game/story_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

extern "C" {
extern char *g_BattleVoiceBases[1];
void ScreenFx_SetFilterOn(bool);
void BattleEvent_UpdateDisplay(BattleUnit *, int);
extern int g_BattleStartVoices[1][2];
int func_08821E40(int);
}

void Battle_DrawPhase4(int a, int b)
{
    Battle_HasFoeCharaFlag((Battle *)a);
}

void Battle_TickEffects(Battle *battle)
{
    for (int i = 0; i < 4; i++) {
        bool has = Battle_UnitAt(battle->units, i) != 0;
        if (has)
            BattleUnit_TickEffects(Battle_UnitAt(battle->units, i), 1);
    }
    g_TickResultFrames = 0;
}

void Battle_DrawTask(Battle *battle)
{
    if (battle->suspended == 0 && battle->resumeRequested == 0) {
        Battle_Draw(battle);
        return;
    }
    Battle_EndResume(battle);
}

static inline int HasUnit(BattleUnit **units, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return units[i] != 0;
}

void Battle_PlaceForTurn(Battle *battle)
{
    BattleUnit **units = battle->units;
    BattleUnit *first = units[0];
    if (first) {
        BattleUnit_SetState((BattleUnitView *)first, 0, 0);
        BattleUnit_Show(first, 1, 3, 0);
        BattleUnit_Show(first, 0, 4, 0);
        first->speed = 2.0f;
        first->frames = 10;
        UnitPosition *positions = g_BattleBasePositions;
        Battle_GetBasePositions(battle, 0, positions, positions + 1);
        Unit_Position(first) = positions[0];
        BattleUnit_Update(first);
    }
    BattleUnit *second = units[1];
    if (second) {
        UnitPosition *positions = g_BattleBasePositions;
        Unit_Position(second) = positions[1];
        BattleUnit_Update(second);
    }
    for (int i = 0; i < 4; ++i) {
        if (HasUnit(units, i)) {
            BattleUnit *unit = Battle_UnitAt(units, i);
            Actor_SetBlinkMode(unit->actor, 2);
            if (i >= 2)
                BattleUnit_SetTurnTarget(Battle_UnitAt(units, i), 0, 0);
        }
    }
}

void Battle_GetUnitPositions(Battle *battle, int mode, UnitPosition *positions)
{
    Vec3A first, origin1, second, origin2;
    Vec3A firstOffset, secondOffset, delta1, delta2;
    Battle_GetBasePositions(battle, mode, positions, positions + 1);
    positions[2] = positions[0];
    positions[3] = positions[1];
    origin1.x = 0.0f;
    origin1.y = 0.0f;
    origin1.z = 0.0f;
    Vfpu_Vec3Sub(&delta1, &origin1, positions);
    Copy(first, delta1);
    Copy(firstOffset, first);
    const Vec3A *firstStep = &firstOffset;
    origin2.x = 0.0f;
    origin2.y = 0.0f;
    origin2.z = 0.0f;
    Vfpu_Vec3Sub(&delta2, &origin2, positions + 1);
    Copy(second, delta2);
    Copy(secondOffset, second);
    const Vec3A *secondStep = &secondOffset;
    Battle_OffsetSupportPos(battle, (Pos3W *)firstStep, (Pos3W *)(positions + 2), 0, 0);
    Battle_OffsetSupportPos(battle, (Pos3W *)secondStep, (Pos3W *)(positions + 3), 1, 0);
}

void Battle_SetCameraPoint(Battle *battle, int cameraUnit, int cameraPoint, float cameraX, float cameraY, float cameraZ)
{
    battle->cameraUnit = cameraUnit;
    battle->cameraPoint = cameraPoint;
    battle->cameraX = cameraX;
    battle->cameraY = cameraY;
    battle->cameraZ = cameraZ;
}

void Battle_SetCameraAngles(Battle *battle, float cameraDist, float cameraPitch, float cameraYaw, float cameraRoll)
{
    battle->cameraDist = cameraDist;
    battle->cameraPitch = cameraPitch;
    battle->cameraYaw = cameraYaw;
    battle->cameraRoll = cameraRoll;
}

typedef struct Camera {
    char pad00[0x48];
    unsigned int flags;
    char pad4C[0x2E4];
    Pos3W position;
    Pos3W focus;
    char pad350[0x160];
    Pos3W nextFocus;
    Pos3W nextPosition;
} Camera;

void Battle_PlaceCamera(Battle *setup)
{
    Camera *camera = ((Camera *)g_Camera);
    Pos3W focus = camera->focus;
    Pos3W position = camera->position;
    Pos3W relative;
    Pos3W pivot;

    Battle_GetAxis(setup, (Pos3W *)&pivot, (Pos3W *)&relative);
    GameCamera_GetUnitPoint((GameCamera *)((Camera *)g_Camera), setup->cameraUnit, setup->cameraPoint,
        (Vec3A *)&position, setup->cameraX, setup->cameraY, setup->cameraZ);
    GameCamera_PlaceAround(((Camera *)g_Camera), (Vec3WA *)&focus, (const Vec3WA *)&position, (const Vec3WA *)&pivot,
        setup->cameraDist, setup->cameraPitch, setup->cameraYaw, setup->cameraRoll);

    ((Camera *)g_Camera)->focus = focus;
    ((Camera *)g_Camera)->position = position;
}

void Battle_PlaceNextCamera(Battle *setup)
{
    Camera *camera = ((Camera *)g_Camera);
    Pos3W focus = camera->focus;
    Pos3W position = camera->position;
    Pos3W relative;
    Pos3W pivot;

    Battle_GetAxis(setup, (Pos3W *)&pivot, (Pos3W *)&relative);
    GameCamera_GetUnitPoint((GameCamera *)((Camera *)g_Camera), setup->cameraUnit, setup->cameraPoint,
        (Vec3A *)&position, setup->cameraX, setup->cameraY, setup->cameraZ);
    GameCamera_PlaceAround(((Camera *)g_Camera), (Vec3WA *)&focus, (const Vec3WA *)&position, (const Vec3WA *)&pivot,
        setup->cameraDist, setup->cameraPitch, setup->cameraYaw, setup->cameraRoll);

    ((Camera *)g_Camera)->nextFocus = focus;
    ((Camera *)g_Camera)->flags |= 0x20;
    ((Camera *)g_Camera)->nextPosition = position;
    ((Camera *)g_Camera)->flags |= 0x20;
}

void Battle_ShowUnits(Battle *battle, const unsigned char *values)
{
    int i;
    for (i = 0; i < 4; ++i) {
        BattleUnit *unit = Battle_UnitAt(battle->units, i);
        if (unit)
            BattleUnit_Show(unit, *(const unsigned char *)((unsigned int)values + i), 0, 0);
    }
}

void Battle_PlayVoice(Battle *battle, int arg1, int arg2)
{
    int v;
    battle->startVoice = -1;
    v = Battle_GetStoryVoice(battle);
    if (v != -1) {
        char *s;
        void *snd;
        int z;
        battle->startVoice = v;
        s = g_BattleVoiceBases[v];
        snd = g_Sound;
        z = 0;
        Sound_PlayVoice((Sound *)snd, (int)s, 1, z, 0, 0x7F);
    }
}

int Battle_IsVoicePlaying(Battle *battle)
{
    if (!(battle->startVoice == -1)) {
        int result = Sound_IsStreamPlaying((Sound *)g_Sound, 1);
        if (result != 0) {
            return 1;
        }
        battle->startVoice = -1;
        return 0;
    }
    return 0;
}

struct Combatant {
    char pad00[0x1B90];
    int character;
};

int Battle_GetPairVoice(Battle *battle, int arg1)
{
    int result = -1;
    int kind[2], character[2];
    BattleUnit **units = battle->units;
    for (int i = 0; i < 2; ++i) {
        if (HasUnit(units, i)) {
            BattleUnit *unit = Battle_UnitAt(units, i);
            kind[i] = unit->kind;
            unit = Battle_UnitAt(units, i);
            Combatant *actor = (Combatant *)unit->actor;
            character[i] = actor->character;
        } else {
            kind[i] = -1;
            character[i] = -1;
        }
    }
    if (kind[0] == CHARA_SABER && character[1] == 246)
        result = 0;
    else if (kind[0] == CHARA_ARCHER && character[1] == 246)
        result = 1;
    else if (kind[0] == CHARA_CASTER && character[1] == 246)
        result = 2;
    else if (kind[0] == CHARA_GILGAMESH && character[1] == 246)
        result = 3;
    else if (kind[0] == CHARA_ELIZABETH_PARTNER &&
             (character[1] == 118 || character[1] == 121 || character[1] == 124 || character[1] == 127))
        result = 4;
    return result;
}

int Battle_IsStartVoicePlaying(Battle *battle)
{
    if (!(battle->startVoice == -1)) {
        int result = Sound_IsStreamPlaying((Sound *)g_Sound, 1);
        if (result != 0) {
            return 1;
        }
        battle->startVoice = -1;
        return 0;
    }
    return 0;
}

void Battle_StopVoice(Battle *battle)
{
    int result = Sound_IsStreamPlaying((Sound *)g_Sound, 1);
    if (result != 0) {
        Sound_StopVoice((Sound *)g_Sound, 1, 0);
    }
    battle->startVoice = -1;
}

static inline int Kind(const BattleUnit *unit)
{
    return unit->kind;
}

static inline void ClearPosition(UnitPosition &position)
{
    position.x = 0;
    position.y = 0;
    position.z = 0;
}

void Battle_GetBasePositions(Battle *battle, int mode, UnitPosition *left, UnitPosition *right)
{
    UnitPosition zero;
    ClearPosition(zero);
    *left = zero;
    ClearPosition(zero);
    *right = zero;
    BattleUnit **units = battle->units;
    switch (mode) {
    case 0:
        left->x = -1.0f;
        right->x = 1.0f;
        break;
    case 3:
        left->x = -1.5f;
        right->x = 1.5f;
        break;
    case 1:
        left->x = -2.0f;
        right->x = 2.0f;
        break;
    default:
        left->x = -4.0f;
        right->x = 4.0f;
        break;
    }
    if (units[0] && units[0]->kind == 0x72)
        left->x -= 1.1f;
    if (units[1]) {
        if (Kind(units[1]) == 0x70 || Kind(units[1]) == 0x71 || Kind(units[1]) == 0x72 || Kind(units[1]) == 0x73 ||
            Kind(units[1]) == 0x74)
            right->x += 1.1f;
        if (Kind(units[1]) == 0x89 || Kind(units[1]) == 0x8A || Kind(units[1]) == 0x8B || Kind(units[1]) == 0x8C ||
            Kind(units[1]) == 0x8D)
            right->x += 1.0f;
    }
}

struct Src {
    char p[0x74];
    int link;
};

void Battle_BindFieldTint(Battle *battle)
{
    int m = BattleEffect_GetFieldSlot();
    if (m != 3) {
        Src *source = (Src *)BattleEffect_GetField(m);
        if (source) {
            for (int i = 0; i < 4; ++i) {
                int has = Battle_UnitAt(battle->units, i) != 0;
                if (has) {
                    BattleUnit *unit = Battle_UnitAt(battle->units, i);
                    *(int *)((char *)unit + 0x1380) = source->link;
                }
            }
        }
    }
}

void Battle_SaveClip(Battle *battle)
{
    battle->savedNear = GameCamera_GetNear(g_Camera);
    battle->savedFar = GameCamera_GetFar(g_Camera);
}

void Battle_RestoreClip(Battle *battle)
{
    GameCamera_SetNear(g_Camera, battle->savedNear);
    GameCamera_SetFar(g_Camera, battle->savedFar);
}

void Battle_OpenEffects(int a)
{
    EffectSystem_OpenBattle(a);
}

void Battle_CloseEffects(Battle *battle)
{
    if (!(battle->effect == 0)) {
        Effect_Delete((Effect *)battle->effect);
        battle->effect = 0;
    }
    EffectSystem_CloseBattle();
}

typedef struct SoundTrack {
    char pad[0x20];
    int track;
} SoundTrack;

void Battle_StartBgm(Battle *battle)
{
    SoundTrack *stream = &(*(SoundTrack *)&g_Sound->channels);
    battle->savedTrack = stream->track;

    BattleUnit **units = battle->units;
    BattleUnit *secondUnit = units[1];
    int second = -1;
    if (secondUnit) {
        second = secondUnit->kind;
    }
    BattleUnit *firstUnit = units[0];
    int first = -1;
    if (firstUnit) {
        first = firstUnit->kind;
    }

    int track = BattleBgm_Find((int)((void *)battle->battleArea), second, first);
    if (battle->savedTrack != track) {
        int pan = 0;
        Sound_PlayVoice(g_Sound, (int)((char *)track), 0, pan, 0, 0x7F);
    } else {
        battle->savedTrack = -1;
    }
    battle->track = track;
}

void Battle_DrawVs(Battle *battle)
{
    BattleHud_UpdateVs(battle->hud);
    BattleHud_DrawVs(battle->hud);
}

void Battle_DrawPhase3(Battle *arg0)
{
}

void Battle_DrawPhase5(Battle *arg0)
{
}

void Battle_DrawPhase6(Battle *arg0)
{
}

void Battle_DrawPhase7(Battle *arg0)
{
}

void Battle_DrawPhase8(Battle *arg0)
{
}

void Battle_DrawPhase9(Battle *arg0)
{
}

typedef struct UnitState {
    char pad[0x50];
    int state;
} UnitState;

int Battle_IsUnitUp(Battle *battle, int index, int arg2)
{
    int result = 1;
    UnitState *unit = (UnitState *)Battle_UnitAt(battle->units, index);
    if (unit->state == 6)
        result = 0;
    return result;
}

struct BattleUnitView : BattleUnit {
    void Clear(int j)
    {
        int word, bit;
        Flag_Split(j, &word, &bit);
        effects[0].flags[word] &= ~(1 << bit);
        effectTurns[0][j] = 0;
        effectAmounts[0][j] = 0;
        effectTypes[0][j] = 0;
        effectIds[0][j] = 0;
    }

    int Value(int j)
    {
        int *v = effectTurns[0];
        return v[j];
    }
};

static inline bool HasFlag(EffectGroup *group, int word, int bit)
{
    return (group->flags[word] & (1u << bit)) != 0;
}

static inline bool HasEffect(BattleUnitView *unit, unsigned flag)
{
    int count = 0;
    int i = 0;
    int word, bit;
    int *wordOut = &word;
    int *bitOut = &bit;
    EffectGroup *group = unit->effects;
    for (; i < 7; ++i, ++group) {
        Flag_Split(flag, wordOut, bitOut);
        if (HasFlag(group, word, bit))
            ++count;
    }
    return count > 0;
}

inline BattleUnitView *At(BattleUnitView **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline unsigned char Locked(Battle *battle, int i)
{
    int r = 0;
    if ((i == 1 && (g_Battle->flags & 0x400)) || battle->undying[i])
        r = 1;
    return r;
}

int Battle_CheckUnitDown(Battle *battle, int i, unsigned char quick)
{
    bool r = 0;
    int pad[2];
    int *w = pad;
    BattleUnitView *unit = At((BattleUnitView **)battle->units, i);
    int locked = Locked(battle, i);
    if (BattleUnit_IsDead(unit) && !locked) {
        if (quick)
            r = 1;
        else if (unit->state != 6 && HasEffect(unit, 0x14)) {
            battle->revived[i] = 1;
            int n = unit->Value(0x14);
            battle->reviveHpPercent[i] = n < 1 ? 1 : n;
            unit->Clear(0x14);
        } else {
            if (unit->state != 6)
                BattleUnit_StartAction(unit, 6);
            r = 1;
        }
    }
    return r;
}

typedef struct UnitStep {
    BattleUnit *unit;
    BattleUnit **slots;
    int index;
} UnitStep;

void Battle_RunUnitEvents(Battle *battle)
{
    int index = 0;
    unsigned short inRange = 1;
    BattleUnit **slots = battle->units;
    do {
        BattleUnit *unit = (index < 0 || !inRange) ? 0 : *slots;
        if (unit) {
            UnitStep saved;
            saved.index = index;
            saved.slots = slots;
            saved.unit = unit;
            BattleUnit_RunShotEvents(saved.unit);
            BattleUnit_RunShakeEvents(saved.unit);
            BattleUnit_RunShowEvents(saved.unit);
            BattleUnit_RunFreezeEvents(saved.unit);
            BattleUnit_RunSlowEvents(saved.unit);
            BattleUnit_RunEffectEvents(saved.unit);
            BattleUnit_RunRollEvents(saved.unit);
            BattleUnit_RunFovEvents(saved.unit);
            BattleUnit_RunNearEvents(saved.unit);
            BattleUnit_RunFarEvents(saved.unit);
            BattleUnit_RunHandEvents(saved.unit);
            BattleUnit_RunWeaponEvents(saved.unit);
            BattleUnit_RunFaceEvents(saved.unit);
            BattleUnit_RunBlinkEvents(saved.unit);
            BattleUnit_RunDamageNumberEvents(saved.unit);
            BattleUnit_RunFieldEvents((&saved)->unit);
            BattleUnit_RunScreenFadeEvents((&saved)->unit);
            BattleUnit_RunHoldEvents((&saved)->unit);
            BattleUnit_RunFieldFadeEvents((&saved)->unit);
            BattleUnit_RunFadeEvents((&saved)->unit);
            BattleUnit_RunActionVoiceEvents((&saved)->unit);
            BattleUnit_RunMoveEvents((&saved)->unit);
            BattleUnit_RunZoomEvents((&saved)->unit);
            BattleUnit_RunShiftEvents((&saved)->unit);
            BattleUnit_RunBloomEvents(saved.unit);
            UnitStep *savedPtr = &saved;
            BattleUnit_RunTextEvents((savedPtr)->unit);
            BattleUnit_RunPropShowEvents((&saved)->unit);
            slots = saved.slots;
            index = (&saved)->index;
        }
        index += 1;
        slots += 1;
        inRange = index < 4;
    } while (inRange);
}

void Battle_PlaceUnits(Battle *battle, int mode)
{
    UnitPosition positions[4];
    Battle_GetUnitPositions(battle, mode, positions);
    for (int i = 0; i < 4; ++i) {
        BattleUnit *unit = Battle_UnitAt(battle->units, i);
        if (unit) {
            Unit_Position(unit) = positions[i];
            BattleUnit_SetTurnTarget(unit, 1, 1);
            int actor = (int)unit->actor;
            if (actor) {
                LookAt_ClearPendingFlag1((ActorMotion *)((char *)actor + 0x630));
                unit->ready = 1;
            }
        }
    }
    for (int i = 0; i < 4; ++i) {
        BattleUnit *unit = Battle_UnitAt(battle->units, i);
        if (unit)
            BattleUnit_Update(unit);
    }
}

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

void Battle_Draw(Battle *battle)
{
    int z = 0;
    if (battle->loadState == 5) {
        BattleHud_Draw(battle->hud);
        Battle_DrawPhase(battle);
        RenderTask_DrawAll(battle->script);
        GameCamera_ApplyViewport((GameCamera *)g_Camera, 0);
        ScreenFx_SetFilterOn(BattleEffect_GetFieldSlot() == 0);
        int i = 0;
        for (; i < 4; i++) {
            bool iValue = At(battle->units, i) != 0;
            if ((iValue) && (!(0x2000 & battle->flags) || i == 0)) {
                int on = 1;
                int c = BattleEffect_GetFieldSlot();
                if ((*battle->units) && (*battle->units)->kind == CHARA_ARCHER && c == 1)
                    on = 0;
                BattleEvent_UpdateDisplay(At(battle->units, i), on);
            }
        }
        if (!battle->endFadeStarted && !(battle->flags & 0x2000)) {
            ScreenBreak_FadeOut();
            battle->endFadeStarted = 1;
            Sound_PlaySeIndex((Sound *)g_Sound, 0x34, z, 0, 0x7F, 0x40);
        }
        BattleFade_Draw((BattleFade *)g_BattleFadeEffect);
    }
}

struct In {
    char pad0[0x1B90];
    int charaId;
};

struct Un {
    char pad0[0x18];
    int kind;
};

struct Ut {
    In *actor;
    char pad4[0x4];
    Un *master;
    char padC[0xC];
    int kind;
};

struct Ls {
    Ut *u[4];

    Ut *At(int i) const
    {
        if (i < 0 || i >= 4)
            return 0;
        return u[i];
    }
};

int Battle_GetStoryVoice(Battle *battle)
{
    int k[2], w[2];
    int r = -1;
    int f = 1;
    for (int i = 0; i < 2; i++) {
        Ut *a = (*(Ls *)&battle->units).At(i);
        k[i] = a->kind;
        a = (*(Ls *)&battle->units).At(i);
        w[i] = a->actor->charaId;
        if (i == 0) {
            a = (*(Ls *)&battle->units).At(i);
            if (a->master) {
                a = (*(Ls *)&battle->units).At(i);
                if (a->master->kind == 1)
                    f = 0;
            }
        }
    }
    if (k[0] == CHARA_SABER) {
        if (w[1] == 0x42)
            r = 0;
        else if (w[1] == 0x44)
            r = 4;
        else if (w[1] == 0x50)
            r = 8;
        else if (w[1] == 0x4C)
            r = 12;
        else if (w[1] == 0x48)
            r = 16;
        else if (w[1] == 0x67)
            r = 20;
        else if (w[1] == 0x54)
            r = 24;
        else if (w[1] == 0x5E)
            r = 29;
        else if (w[1] == 0x62)
            r = 33;
        else if (w[1] == 0x7A)
            r = 37;
        else if (w[1] == 0x72)
            r = 41;
        else if (w[1] == 0x7D)
            r = 45;
        else if (w[1] == 0x51)
            r = 50;
        else if (w[1] == 0x55)
            r = 51;
        else if (w[1] == 0x57)
            r = 53;
        else if (w[1] == 0x66)
            r = 54;
    } else if (k[0] == CHARA_ARCHER) {
        if (w[1] == 0x42)
            r = 1;
        else if (w[1] == 0x44)
            r = 5;
        else if (w[1] == 0x50)
            r = 9;
        else if (w[1] == 0x4C)
            r = 13;
        else if (w[1] == 0x48)
            r = 17;
        else if (w[1] == 0x67)
            r = 21;
        else if (w[1] == 0x54)
            r = f ? 0x19 : 0x1A;
        else if (w[1] == 0x5E)
            r = 30;
        else if (w[1] == 0x62)
            r = 34;
        else if (w[1] == 0x7A)
            r = 38;
        else if (w[1] == 0x72)
            r = 42;
        else if (w[1] == 0x7D)
            r = 46;
        else if (w[1] == 0x51)
            r = 50;
        else if (w[1] == 0x55)
            r = f ? 0x33 : 0x34;
        else if (w[1] == 0x57)
            r = 53;
        else if (w[1] == 0x66)
            r = 54;
    } else if (k[0] == CHARA_CASTER) {
        if (w[1] == 0x42)
            r = 2;
        else if (w[1] == 0x44)
            r = 6;
        else if (w[1] == 0x50)
            r = 10;
        else if (w[1] == 0x4C)
            r = 14;
        else if (w[1] == 0x48)
            r = 18;
        else if (w[1] == 0x67)
            r = 22;
        else if (w[1] == 0x54)
            r = 27;
        else if (w[1] == 0x5E)
            r = 31;
        else if (w[1] == 0x62)
            r = 35;
        else if (w[1] == 0x7A)
            r = 39;
        else if (w[1] == 0x72)
            r = 43;
        else if (w[1] == 0x7D)
            r = 47;
        else if (w[1] == 0x51)
            r = 50;
        else if (w[1] == 0x55)
            r = 51;
        else if (w[1] == 0x57)
            r = 53;
        else if (w[1] == 0x66)
            r = 54;
    } else if (k[0] == CHARA_GILGAMESH) {
        if (w[1] == 0x42)
            r = 3;
        else if (w[1] == 0x44)
            r = 7;
        else if (w[1] == 0x50)
            r = 11;
        else if (w[1] == 0x4C)
            r = 15;
        else if (w[1] == 0x48)
            r = 19;
        else if (w[1] == 0x67)
            r = 23;
        else if (w[1] == 0x54)
            r = 28;
        else if (w[1] == 0x5E)
            r = 32;
        else if (w[1] == 0x62)
            r = 36;
        else if (w[1] == 0x7A)
            r = 40;
        else if (w[1] == 0x72)
            r = 44;
        else if (w[1] == 0x7D)
            r = 48;
        else if (w[1] == 0x51)
            r = 50;
        else if (w[1] == 0x55)
            r = 51;
        else if (w[1] == 0x57)
            r = 53;
        else if (w[1] == 0x66)
            r = 54;
    } else if (k[0] == CHARA_ELIZABETH_PARTNER) {
        if (w[1] == 0x76 || w[1] == 0x79 || w[1] == 0x7C || w[1] == 0x7F)
            r = 0x31;
    }
    return r;
}

inline bool Has(BattleUnit **u, int i)
{
    bool r = At(u, i) != 0;
    return r;
}

inline int Pick(Rng &r, const int *t, int k)
{
    int n = k;
    return t[r.Next() % n];
}

struct T {
    int kind[2];
    int type[2];
};

inline int Sp(int k)
{
    if (k == CHARA_SABER || k == CHARA_ARCHER || k == CHARA_CASTER || k == CHARA_GILGAMESH)
        return 1;
    return 0;
}

void Battle_PlayStartVoice(Battle *battle, int who)
{
    battle->startVoice = -1;
    if (who == 0 && Flag_Get(FLAG_AI_MOTIONS_OFF))
        return;
    int k = Battle_GetPairVoice(battle, who);
    if (k != -1) {
        battle->startVoice = k;
        int z = 0;
        int id = g_BattleStartVoices[k][who];
        Sound_PlayVoice(g_Sound, id, 1, z, 0, 0x7F);
    } else {
        T t;
        BattleUnit *unit;
        struct T *w = &t;
        for (int i = 0; i < 2; i++) {
            if (Has(battle->units, i)) {
                unit = At(battle->units, i);
                t.kind[i] = unit->kind;
                unit = At(battle->units, i);
                t.type[i] = Chara_GetKind(unit->actor);
            } else {
                t.kind[i] = -1;
                t.type[i] = -1;
            }
        }
        int sp = Sp(t.kind[0]);
        BattleUnit **us = battle->units;
        Rng r;
        if (sp || t.kind[0] == CHARA_ELIZABETH_PARTNER || t.kind[0] == CHARA_GAWAIN || t.kind[0] == CHARA_GAWAIN_2) {
            BattleUnit *unit;
            BattleUnit *tgt = 0;
            int line = -1;
            if (who == 0) {
                int q = Story_IsEarly();
                if (!(Chara_GetHpPercent(us[0]->actor) < 30.0f)) {
                    tgt = us[0];
                    int kd = t.kind[0];
                    if (kd == 0x26) {
                        int a[2] = {0x6A, 0x6B};
                        line = Pick(r, a, 2);
                    } else if (kd == 0x1E || kd == 0x1F)
                        line = 0x6A;
                    else if (q) {
                        int a[3] = {0x6A, 0x6B, 0x6C};
                        line = Pick(r, a, 3);
                    } else {
                        int a[3] = {0x6D, 0x6E, 0x6F};
                        line = Pick(r, a, 3);
                    }
                }
            } else if (t.type[1] == 1 && !func_08821E40(t.kind[1])) {
                line = 0x6A;
                if (battle->flags & 8)
                    tgt = us[1];
                else if (us[1]->master) {
                    tgt = r.Next() % 2 == 0 ? us[1] : us[1]->master;
                } else
                    tgt = us[1];
            } else if (t.kind[1] == 0x65) {
                unit = us[1];
                if (((int *)unit)[2])
                    tgt = unit->master;
            }
            if (tgt && line != -1) {
                battle->startVoice = 5;
                CharaSound_PlayVoice(tgt->kind, line, 0, 0x7F);
            }
        }
    }
}
