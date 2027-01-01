#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/game_camera.h"
#include "game/battle_param.h"
#include "game/actor_funcs.h"
#include "game/atrac.h"
#include "game/battle.h"
#include "game/battle_bgm_funcs.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_event_funcs.h"
#include "game/battle_fade_funcs.h"
#include "game/battle_fade_globals.h"
#include "game/battle_funcs.h"
#include "game/battle_globals.h"
#include "game/battle_globals_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_movement.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/bg_field.h"
#include "game/camera_globals.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_sound_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/libc_funcs.h"
#include "game/look_at_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/render_task_funcs.h"
#include "game/rng.h"
#include "game/screen_break_funcs.h"
#include "game/screen_fx_funcs.h"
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
extern REF(char) g_BattleVoiceBases[UNSIZED];
extern int g_BattleStartVoices[UNSIZED][2];
}

void Battle_DrawPhase4(Battle *battle)
{
    Battle_HasFoeCharaFlag(battle);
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

static inline int HasUnit(REF(BattleUnit) * units, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return units[i] != 0;
}

void Battle_PlaceForTurn(Battle *battle)
{
    REF(BattleUnit) *units = battle->units;
    BattleUnit *first = units[0];
    if (first) {
        BattleUnit_SetState(first, 0, 0);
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

// GameCamera with vectors that copy as whole structs
struct PlacedCamera {
    char pad00[0x48];
    unsigned int flags;
    char pad4C[0x2E4];
    Pos3W target;
    Pos3W eye;
    char pad350[0x160];
    Pos3W moveToEye;
    Pos3W moveToTarget;
};

void Battle_PlaceCamera(Battle *setup)
{
    PlacedCamera *camera = (PlacedCamera *)g_Camera;
    Pos3W eye = camera->eye;
    Pos3W target = camera->target;
    Pos3W relative;
    Pos3W pivot;

    Battle_GetAxis(setup, &pivot, &relative);
    GameCamera_GetUnitPoint(g_Camera, setup->cameraUnit, setup->cameraPoint, (Vec3A *)&target, setup->cameraX,
        setup->cameraY, setup->cameraZ);
    GameCamera_PlaceAround((Camera *)g_Camera, (Vec3WA *)&eye, (const Vec3WA *)&target, (const Vec3WA *)&pivot,
        setup->cameraDist, setup->cameraPitch, setup->cameraYaw, setup->cameraRoll);

    ((PlacedCamera *)g_Camera)->eye = eye;
    ((PlacedCamera *)g_Camera)->target = target;
}

void Battle_PlaceNextCamera(Battle *setup)
{
    PlacedCamera *camera = (PlacedCamera *)g_Camera;
    Pos3W eye = camera->eye;
    Pos3W target = camera->target;
    Pos3W relative;
    Pos3W pivot;

    Battle_GetAxis(setup, &pivot, &relative);
    GameCamera_GetUnitPoint(g_Camera, setup->cameraUnit, setup->cameraPoint, (Vec3A *)&target, setup->cameraX,
        setup->cameraY, setup->cameraZ);
    GameCamera_PlaceAround((Camera *)g_Camera, (Vec3WA *)&eye, (const Vec3WA *)&target, (const Vec3WA *)&pivot,
        setup->cameraDist, setup->cameraPitch, setup->cameraYaw, setup->cameraRoll);

    ((PlacedCamera *)g_Camera)->moveToEye = eye;
    g_Camera->flags |= CAMERA_DIRTY;
    ((PlacedCamera *)g_Camera)->moveToTarget = target;
    g_Camera->flags |= CAMERA_DIRTY;
}

void Battle_ShowUnits(Battle *battle, const unsigned char *values)
{
    int i;
    for (i = 0; i < 4; ++i) {
        BattleUnit *unit = Battle_UnitAt(battle->units, i);
        if (unit)
            BattleUnit_Show(unit, *(const unsigned char *)((UAddr)values + i), 0, 0);
    }
}

void Battle_PlayVoice(Battle *battle, int unused, int unused2)
{
    battle->startVoice = -1;
    int voice = Battle_GetStoryVoice(battle);
    if (voice != -1) {
        battle->startVoice = voice;
        const char *base = g_BattleVoiceBases[voice];
        int resume = 0;
        Sound_PlayVoice(g_Sound, (Addr)base, 1, resume, 0, 0x7F);
    }
}

int Battle_IsVoicePlaying(Battle *battle)
{
    if (!(battle->startVoice == -1)) {
        int result = Sound_IsStreamPlaying(g_Sound, 1);
        if (result != 0) {
            return 1;
        }
        battle->startVoice = -1;
        return 0;
    }
    return 0;
}

int Battle_GetPairVoice(Battle *battle, int unused)
{
    int result = -1;
    int kind[2], character[2];
    REF(BattleUnit) *units = battle->units;
    for (int i = 0; i < 2; ++i) {
        if (HasUnit(units, i)) {
            BattleUnit *unit = Battle_UnitAt(units, i);
            kind[i] = unit->kind;
            unit = Battle_UnitAt(units, i);
            Actor *actor = unit->actor;
            character[i] = actor->charaId;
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
        int result = Sound_IsStreamPlaying(g_Sound, 1);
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
    int result = Sound_IsStreamPlaying(g_Sound, 1);
    if (result != 0) {
        Sound_StopVoice(g_Sound, 1, 0);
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
    REF(BattleUnit) *units = battle->units;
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
    int slot = BattleEffect_GetFieldSlot();
    if (slot != 3) {
        BgField *field = (BgField *)BattleEffect_GetField(slot);
        if (field) {
            for (int i = 0; i < 4; ++i) {
                int has = Battle_UnitAt(battle->units, i) != 0;
                if (has) {
                    BattleUnit *unit = Battle_UnitAt(battle->units, i);
                    unit->fieldLink = ((Src *)field)->link;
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

void Battle_OpenEffects(Addr a)
{
    EffectSystem_OpenBattle(a);
}

void Battle_CloseEffects(Battle *battle)
{
    if (!(battle->effect == 0)) {
        Effect_Delete((Effect *)AS_POINTER(battle->effect));
        battle->effect = 0;
    }
    EffectSystem_CloseBattle();
}

void Battle_StartBgm(Battle *battle)
{
    Atrac *stream = (Atrac *)&g_Sound->channels;
    battle->savedTrack = stream->voiceId;

    REF(BattleUnit) *units = battle->units;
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

    int track = BattleBgm_Find((int)battle->battleArea, second, first);
    if (battle->savedTrack != track) {
        int pan = 0;
        Sound_PlayVoice(g_Sound, track, 0, pan, 0, 0x7F);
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

void Battle_DrawPhase3(Battle *battle)
{
}

void Battle_DrawPhase5(Battle *battle)
{
}

void Battle_DrawPhase6(Battle *battle)
{
}

void Battle_DrawPhase7(Battle *battle)
{
}

void Battle_DrawPhase8(Battle *battle)
{
}

void Battle_DrawPhase9(Battle *battle)
{
}

int Battle_IsUnitUp(Battle *battle, int index, int unused)
{
    int up = 1;
    BattleUnit *unit = Battle_UnitAt(battle->units, index);
    if (unit->state == 6)
        up = 0;
    return up;
}

static inline bool HasFlag(EffectGroup *group, int word, int bit)
{
    return (group->flags[word] & (1u << bit)) != 0;
}

static inline bool HasEffect(BattleUnit *unit, unsigned flag)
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

inline BattleUnit *At(REF(BattleUnit) * u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline unsigned char Locked(Battle *battle, int i)
{
    int r = 0;
    if ((i == 1 && (g_Battle->flags & BATTLE_ENEMY_UNDYING)) || battle->undying[i])
        r = 1;
    return r;
}

int Battle_CheckUnitDown(Battle *battle, int i, unsigned char onlyChecks)
{
    bool isDown = 0;
    int unused[2];
    int *unusedPtr = unused;
    BattleUnit *unit = At(battle->units, i);
    int locked = Locked(battle, i);
    if (BattleUnit_IsDead(unit) && !locked) {
        if (onlyChecks)
            isDown = 1;
        else if (unit->state != 6 && HasEffect(unit, 0x14)) {
            battle->revived[i] = 1;
            int percent = unit->GetEffectTurns(0, 0x14);
            battle->reviveHpPercent[i] = percent < 1 ? 1 : percent;
            unit->ClearEffect(0, 0x14);
        } else {
            if (unit->state != 6)
                BattleUnit_StartAction(unit, 6);
            isDown = 1;
        }
    }
    return isDown;
}

typedef struct UnitStep {
    REF(BattleUnit) unit;
    REF(REF(BattleUnit)) slots;
    int index;
} UnitStep;

void Battle_RunUnitEvents(Battle *battle)
{
    int index = 0;
    unsigned short inRange = 1;
    REF(BattleUnit) *slots = battle->units;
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
            BattleUnit_RunFieldEvents(saved.unit);
            BattleUnit_RunScreenFadeEvents(saved.unit);
            BattleUnit_RunHoldEvents(saved.unit);
            BattleUnit_RunFieldFadeEvents(saved.unit);
            BattleUnit_RunFadeEvents(saved.unit);
            BattleUnit_RunActionVoiceEvents(saved.unit);
            BattleUnit_RunMoveEvents(saved.unit);
            BattleUnit_RunZoomEvents(saved.unit);
            BattleUnit_RunShiftEvents(saved.unit);
            BattleUnit_RunBloomEvents(saved.unit);
            UnitStep *savedPtr = &saved;
            BattleUnit_RunTextEvents(savedPtr->unit);
            BattleUnit_RunPropShowEvents(saved.unit);
            slots = saved.slots;
            index = saved.index;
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
            Actor *actor = unit->actor;
            if (actor) {
                LookAt_ClearPendingFlag1(&actor->motion);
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

void Battle_Draw(Battle *battle)
{
    int z = 0;
    if (battle->loadState == 5) {
        BattleHud_Draw(battle->hud);
        Battle_DrawPhase(battle);
        RenderTask_DrawAll(battle->script);
        GameCamera_ApplyViewport(g_Camera, 0);
        ScreenFx_SetFilterOn(BattleEffect_GetFieldSlot() == 0);
        int i = 0;
        for (; i < 4; i++) {
            bool iValue = At(battle->units, i) != 0;
            if (iValue && (!(0x2000 & battle->flags) || i == 0)) {
                bool on = true;
                int c = BattleEffect_GetFieldSlot();
                if ((*battle->units) && (*battle->units)->kind == CHARA_ARCHER && c == 1)
                    on = false;
                BattleEvent_UpdateDisplay(At(battle->units, i), on);
            }
        }
        if (!battle->endFadeStarted && !(battle->flags & BATTLE_UNLOCKS_HOUGU)) {
            ScreenBreak_FadeOut();
            battle->endFadeStarted = 1;
            Sound_PlaySeIndex(g_Sound, 0x34, z, 0, 0x7F, 0x40);
        }
        BattleFade_Draw(g_BattleFadeEffect);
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
    REF(In) actor;
    char pad4[0x4];
    REF(Un) master;
    char padC[0xC];
    int kind;
};

struct Ls {
    REF(Ut) u[4];

    Ut *At(int i) const
    {
        if (i < 0 || i >= 4)
            return 0;
        return u[i];
    }
};

#define STORY_VOICE(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p)                                                    \
    if (charaIds[1] == 0x42)                                                                                           \
        voice = a;                                                                                                     \
    else if (charaIds[1] == 0x44)                                                                                      \
        voice = b;                                                                                                     \
    else if (charaIds[1] == 0x50)                                                                                      \
        voice = c;                                                                                                     \
    else if (charaIds[1] == 0x4C)                                                                                      \
        voice = d;                                                                                                     \
    else if (charaIds[1] == 0x48)                                                                                      \
        voice = e;                                                                                                     \
    else if (charaIds[1] == 0x67)                                                                                      \
        voice = f;                                                                                                     \
    else if (charaIds[1] == 0x54)                                                                                      \
        voice = g;                                                                                                     \
    else if (charaIds[1] == 0x5E)                                                                                      \
        voice = h;                                                                                                     \
    else if (charaIds[1] == 0x62)                                                                                      \
        voice = i;                                                                                                     \
    else if (charaIds[1] == 0x7A)                                                                                      \
        voice = j;                                                                                                     \
    else if (charaIds[1] == 0x72)                                                                                      \
        voice = k;                                                                                                     \
    else if (charaIds[1] == 0x7D)                                                                                      \
        voice = l;                                                                                                     \
    else if (charaIds[1] == 0x51)                                                                                      \
        voice = m;                                                                                                     \
    else if (charaIds[1] == 0x55)                                                                                      \
        voice = n;                                                                                                     \
    else if (charaIds[1] == 0x57)                                                                                      \
        voice = o;                                                                                                     \
    else if (charaIds[1] == 0x66)                                                                                      \
    voice = p

int Battle_GetStoryVoice(Battle *battle)
{
    int kinds[2], charaIds[2];
    int voice = -1;
    int masterIsOther = 1;
    for (int i = 0; i < 2; i++) {
        Ut *unit = (*(Ls *)&battle->units).At(i);
        kinds[i] = unit->kind;
        unit = (*(Ls *)&battle->units).At(i);
        charaIds[i] = unit->actor->charaId;
        if (i == 0) {
            unit = (*(Ls *)&battle->units).At(i);
            if (unit->master) {
                unit = (*(Ls *)&battle->units).At(i);
                if (unit->master->kind == 1)
                    masterIsOther = 0;
            }
        }
    }
    if (kinds[0] == CHARA_SABER) {
        STORY_VOICE(0, 4, 8, 12, 16, 20, 24, 29, 33, 37, 41, 45, 50, 51, 53, 54);
    } else if (kinds[0] == CHARA_ARCHER) {
        STORY_VOICE(1, 5, 9, 13, 17, 21, masterIsOther ? 0x19 : 0x1A, 30, 34, 38, 42, 46, 50,
            masterIsOther ? 0x33 : 0x34, 53, 54);
    } else if (kinds[0] == CHARA_CASTER) {
        STORY_VOICE(2, 6, 10, 14, 18, 22, 27, 31, 35, 39, 43, 47, 50, 51, 53, 54);
    } else if (kinds[0] == CHARA_GILGAMESH) {
        STORY_VOICE(3, 7, 11, 15, 19, 23, 28, 32, 36, 40, 44, 48, 50, 51, 53, 54);
    } else if (kinds[0] == CHARA_ELIZABETH_PARTNER) {
        if (charaIds[1] == 0x76 || charaIds[1] == 0x79 || charaIds[1] == 0x7C || charaIds[1] == 0x7F)
            voice = 0x31;
    }
    return voice;
}

inline bool Has(REF(BattleUnit) * u, int i)
{
    bool r = At(u, i) != 0;
    return r;
}

inline int PickVoiceOf(Rng &rng, const int *voices, int count)
{
    int size = count;
    return voices[rng.Next() % size];
}

struct T {
    int kind[2];
    int type[2];
};

inline int IsMainServant(int kind)
{
    if (kind == CHARA_SABER || kind == CHARA_ARCHER || kind == CHARA_CASTER || kind == CHARA_GILGAMESH)
        return 1;
    return 0;
}

void Battle_PlayStartVoice(Battle *battle, int side)
{
    battle->startVoice = -1;
    if (side == 0 && Flag_Get(FLAG_AI_MOTIONS_OFF))
        return;
    int pairVoice = Battle_GetPairVoice(battle, side);
    if (pairVoice != -1) {
        battle->startVoice = pairVoice;
        int delay = 0;
        int id = g_BattleStartVoices[pairVoice][side];
        Sound_PlayVoice(g_Sound, id, 1, delay, 0, 0x7F);
    } else {
        T sides;
        BattleUnit *unit;
        struct T *sidesPtr = &sides;
        for (int i = 0; i < 2; i++) {
            if (Has(battle->units, i)) {
                unit = At(battle->units, i);
                sides.kind[i] = unit->kind;
                unit = At(battle->units, i);
                sides.type[i] = Chara_GetKind(unit->actor);
            } else {
                sides.kind[i] = -1;
                sides.type[i] = -1;
            }
        }
        int isServant = IsMainServant(sides.kind[0]);
        REF(BattleUnit) *units = battle->units;
        Rng rng;
        if (isServant || sides.kind[0] == CHARA_ELIZABETH_PARTNER || sides.kind[0] == CHARA_GAWAIN ||
            sides.kind[0] == CHARA_GAWAIN_2) {
            BattleUnit *unit;
            BattleUnit *speaker = 0;
            int line = -1;
            if (side == 0) {
                int isEarly = Story_IsEarly();
                if (!(Chara_GetHpPercent(units[0]->actor) < 30.0f)) {
                    speaker = units[0];
                    int kd = sides.kind[0];
                    if (kd == 0x26) {
                        int lines[2] = {0x6A, 0x6B};
                        line = PickVoiceOf(rng, lines, 2);
                    } else if (kd == 0x1E || kd == 0x1F)
                        line = 0x6A;
                    else if (isEarly) {
                        int lines[3] = {0x6A, 0x6B, 0x6C};
                        line = PickVoiceOf(rng, lines, 3);
                    } else {
                        int lines[3] = {0x6D, 0x6E, 0x6F};
                        line = PickVoiceOf(rng, lines, 3);
                    }
                }
            } else if (sides.type[1] == 1 && !CharaId_IsSilentServant(sides.kind[1])) {
                line = 0x6A;
                if (battle->flags & 8)
                    speaker = units[1];
                else if (units[1]->master) {
                    speaker = rng.Next() % 2 == 0 ? units[1] : units[1]->master;
                } else
                    speaker = units[1];
            } else if (sides.kind[1] == 0x65) {
                unit = units[1];
                if (((int *)unit)[2])
                    speaker = unit->master;
            }
            if (speaker && line != -1) {
                battle->startVoice = 5;
                CharaSound_PlayVoice(speaker->kind, line, 0, 0x7F);
            }
        }
    }
}

inline int IsMainServantId(int id)
{
    if (id == CHARA_SABER || id == CHARA_ARCHER || id == CHARA_CASTER || id == CHARA_GILGAMESH)
        return 1;
    return 0;
}

inline unsigned char IsPlayableServantId(int id)
{
    int r = 0;
    if (id == CHARA_SABER || id == CHARA_ARCHER || id == CHARA_CASTER || id == CHARA_GILGAMESH ||
        id == CHARA_ELIZABETH_PARTNER)
        r = 1;
    return r;
}

inline int Lv(int r, const unsigned char &w)
{
    return r < 3 ? 0xF : w ? 0xE : 0xF;
}

inline int PickStartVoice(Rng &rng, const int *voices, int count, const int *extra, int extraCount)
{
    int i = rng.Next() % (extraCount + count);
    int voice;
    if (i >= count) {
        i -= count;
        voice = extra[i];
    } else
        voice = voices[i];
    return voice;
}

static inline int PickReadVoice(int mode, int (&voices)[2], int count)
{
    if (mode == 1) {
        voices[0] = 0x2F16;
        count = 1;
    } else if (mode == 2) {
        voices[0] = 0x2F17;
        count = 1;
    } else if (mode == 3) {
        voices[0] = 0x2F18;
        count = 1;
    } else if (mode == 4) {
        voices[0] = 0x2F19;
        count = 1;
    }
    return count;
}

#define ONE_VOICE(a)                                                                                                   \
    {                                                                                                                  \
        extraLines[0] = a;                                                                                             \
        extraCount = 1;                                                                                                \
    }
#define TWO_VOICES(a, b)                                                                                               \
    {                                                                                                                  \
        extraLines[0] = a;                                                                                             \
        extraLines[1] = b;                                                                                             \
        extraCount = 2;                                                                                                \
    }
#define BY_STORY(early, late)                                                                                          \
    {                                                                                                                  \
        int line = late;                                                                                               \
        if (isEarly)                                                                                                   \
            line = early;                                                                                              \
        startLine = line;                                                                                              \
    }

void Battle_PlayTurnVoice(Battle *battle)
{
    int ids[2], charaIds[2];
    unsigned char healthy[2];
    int charaKinds[2];
    int voice = -1;
    BattleUnit *speaker = 0;
    BattleUnitArray &units = battle->unitArray;
    int arg = 0;
    for (int i = 0; i < 2; i++) {
        ids[i] = -1;
        charaIds[i] = -1;
        healthy[i] = 0;
        charaKinds[i] = -1;
        BattleUnit *unit = units.At(i);
        if (unit) {
            ids[i] = unit->kind;
            charaIds[i] = unit->actor->charaId;
            healthy[i] = Chara_GetHpPercent(unit->actor) >= 50.0f;
            charaKinds[i] = Chara_GetKind(unit->actor);
        }
    }
    unsigned char isPartner = IsPlayableServantId(ids[0]);
    unsigned char isEarly = Story_IsEarly();
    bool hasMaster = units.u[1]->master != 0;
    int saysExtra = 0;
    Rng g;
    if (!isPartner)
        return;
    if (!battle->turn) {
        Battle_PlayVoice(battle, 0, 0);
        if (battle->startVoice != -1)
            return;
    }
    if (charaIds[1] == 0x6E && !battle->turn)
        saysExtra = g.Next() % 2 == 0;
    char delay = 0;
    if (charaIds[1] == 0xFB && !battle->turn) {
        speaker = units.u[0];
        voice = 0x2F;
    } else if (charaIds[1] == 0x43 && !battle->turn) {
        speaker = units.u[0];
        voice = 0x30;
    } else if ((charaIds[1] == 0xF8 || charaIds[1] == 0xFA) && !battle->turn) {
        speaker = units.u[0];
        voice = 0x31;
    } else if (charaIds[1] == 0xC2 && !battle->turn && units.u[1]->GetMaster()) {
        speaker = units.u[1]->GetMaster();
        voice = 0x34;
    } else if (saysExtra) {
        speaker = units.u[0];
        voice = 0x33;
    } else if (Battle_IsHouguComing()) {
        speaker = units.u[1];
        voice = 0x20;
    } else if (Battle_HadHouguCmd(1)) {
        speaker = units.u[1];
        voice = 0x1F;
        battle->voiceFlags |= BATTLE_SAID_FOE_USED_HOUGU;
    } else if (Battle_IsHouguForeseen() && !(battle->voiceFlags & BATTLE_SAID_HOUGU_FORESEEN)) {
        speaker = units.u[0];
        voice = 0x10;
        battle->voiceFlags |= BATTLE_SAID_HOUGU_FORESEEN;
    } else if (Battle_CanUnitUseHougu(0) && !(battle->voiceFlags & BATTLE_SAID_HOUGU_READY)) {
        speaker = units.u[0];
        voice = 0x11;
        battle->voiceFlags |= BATTLE_SAID_HOUGU_READY;
    } else if (!battle->turn) {
        if (g.Next() % 3 != 0) {
            BattleUnit *unit = units.u[0];
            int startLine = -1;
            int k = 0;
            if (unit)
                k = Actor_CompareLevel(unit->actor, units.u[1]->actor);
            Battle *battle = Battle_Get();
            int mode = 0;
            if (battle) {
                LayoutColor *costumes = (LayoutColor *)&battle->costumes;
                mode = costumes->word;
            }
            if (unit) {
                if (IsMainServantId(unit->kind) && Flag_Get(FLAG_AI_MOTIONS_OFF))
                    startLine = -1;
                else if (ids[0] == 0x11) {
                    if (k == 0 && charaKinds[1] != 1)
                        startLine = 0x2E31;
                    else if (k == 2 && charaKinds[1] != 1)
                        BY_STORY(0x2E32, 0x2E33) else
                        {
                            int extraLines[2], earlyLines[2], lateLines[3];
                            extraLines[0] = -1;
                            extraLines[1] = -1;
                            int extraCount = 0;
                            if (mode == 1)
                                ONE_VOICE(0x2E34)
                            else if (mode == 2)
                                ONE_VOICE(0x2E35)
                            else if (mode == 3)
                                ONE_VOICE(0x2E36) else if (mode == 4) TWO_VOICES(0x2E37, 0x2E38) if (isEarly)
                                {
                                    earlyLines[0] = 0x2E2C;
                                    earlyLines[1] = 0x2E2D;
                                    startLine = PickStartVoice(g, earlyLines, 2, extraLines, extraCount);
                                }
                            else {
                                lateLines[0] = 0x2E2E;
                                lateLines[1] = 0x2E2F;
                                lateLines[2] = 0x2E30;
                                startLine = PickStartVoice(g, lateLines, 3, extraLines, extraCount);
                            }
                        }
                } else if (ids[0] == 0x12) {
                    if (k == 0 && charaKinds[1] != 1)
                        startLine = 0x2F13;
                    else if (k == 2 && charaKinds[1] != 1)
                        BY_STORY(0x2F14, 0x2F15) else
                        {
                            int extraLines[2], earlyLines[2], lateLines[3];
                            extraLines[0] = -1;
                            extraLines[1] = -1;
                            int extraCount = 0;
                            extraCount = PickReadVoice(mode, extraLines, extraCount);
                            if (isEarly) {
                                earlyLines[0] = 0x2F0E;
                                earlyLines[1] = 0x2F0F;
                                startLine = PickStartVoice(g, earlyLines, 2, extraLines, extraCount);
                            } else {
                                lateLines[0] = 0x2F10;
                                lateLines[1] = 0x2F11;
                                lateLines[2] = 0x2F12;
                                startLine = PickStartVoice(g, lateLines, 3, extraLines, extraCount);
                            }
                        }
                } else if (ids[0] == 0x13) {
                    if (k == 0 && charaKinds[1] != 1)
                        startLine = 0x2FEB;
                    else if (k == 2 && charaKinds[1] != 1)
                        BY_STORY(0x2FEC, 0x2FED) else
                        {
                            int extraLines[2], earlyLines[4], lateLines[4];
                            extraLines[0] = -1;
                            extraLines[1] = -1;
                            int extraCount = 0;
                            if (mode == 1)
                                ONE_VOICE(0x2FEE)
                            else if (mode == 2)
                                TWO_VOICES(0x2FEF, 0x2FF0)
                            else if (mode == 3)
                                ONE_VOICE(0x2FF1) else if (mode == 4) TWO_VOICES(0x2FF2, 0x2FF3) if (isEarly)
                                {
                                    earlyLines[0] = 0x2FE3;
                                    earlyLines[1] = 0x2FE4;
                                    earlyLines[2] = 0x2FE7;
                                    earlyLines[3] = 0x2FE8;
                                    startLine = PickStartVoice(g, earlyLines, 4, extraLines, extraCount);
                                }
                            else {
                                lateLines[0] = 0x2FE7;
                                lateLines[1] = 0x2FE8;
                                lateLines[2] = 0x2FE9;
                                lateLines[3] = 0x2FEA;
                                startLine = PickStartVoice(g, lateLines, 4, extraLines, extraCount);
                            }
                        }
                } else if (ids[0] == 0x14) {
                    if (k == 0 && charaKinds[1] != 1)
                        startLine = 0x3087;
                    else if (k == 2 && charaKinds[1] != 1)
                        BY_STORY(0x3088, 0x3089) else
                        {
                            int extraLines[2], earlyLines[2], lateLines[2];
                            extraLines[0] = -1;
                            extraLines[1] = -1;
                            int extraCount = 0;
                            if (mode == 1) {
                            } else if (mode == 2)
                                ONE_VOICE(0x308A)
                            else if (mode == 3)
                                TWO_VOICES(0x308B, 0x308C) else if (mode == 4) TWO_VOICES(0x308D, 0x308E) if (isEarly)
                                {
                                    earlyLines[0] = 0x3083;
                                    earlyLines[1] = 0x3084;
                                    startLine = PickStartVoice(g, earlyLines, 2, extraLines, extraCount);
                                }
                            else {
                                lateLines[0] = 0x3085;
                                lateLines[1] = 0x3086;
                                startLine = PickStartVoice(g, lateLines, 2, extraLines, extraCount);
                            }
                        }
                }
            }
            if (startLine != -1) {
                Sound_PlayVoice(g_Sound, startLine, 1, delay, 0, 0x7F);
            }
        }
        return;
    } else if (charaKinds[1] == 1 && !CharaId_IsSilentServant(ids[1])) {
        int foeLine = -1;
        if (8 & battle->flags) {
            if (healthy[1] && !(battle->voiceFlags & BATTLE_SAID_FOE_HEALTHY)) {
                foeLine = 0;
                battle->voiceFlags |= BATTLE_SAID_FOE_HEALTHY;
            } else if (!healthy[1] && !(battle->voiceFlags & BATTLE_SAID_FOE_HURT)) {
                foeLine = 1;
                battle->voiceFlags |= BATTLE_SAID_FOE_HURT;
                arg = 0;
            }
        }
        if (foeLine != -1) {
            speaker = units.u[1];
            if (foeLine == 0)
                voice = 0x1D;
            else if (foeLine == 1)
                voice = 0x1E;
        } else if (g.Next() % 2 == 0) {
            speaker = units.u[0];
            voice = Lv(Battle_GetInfoRank(battle, 1, 3, 1), healthy[0]);
        } else {
            voice = healthy[1] ? 0xE : 0xF;
            if (hasMaster) {
                if ((g.Next() % 2) == 0)
                    speaker = units.u[1];
                else
                    speaker = units.u[1]->master;
            } else
                speaker = units.u[1];
        }
    } else {
        int ownTurn = 1;
        if (ids[1] == 0x65 && hasMaster) {
            if (g.Next() % 2 == 0)
                ownTurn = 1;
            else {
                ownTurn = 0;
                int line = 0xF;
                if (healthy[1])
                    line = 0xE;
                BattleUnit *unit = units.u[1];
                speaker = unit->master;
                voice = line;
            }
        }
        if (ownTurn) {
            speaker = units.u[0];
            voice = healthy[0] ? 0xE : 0xF;
        }
    }
    if (speaker && voice != -1) {
        if (IsMainServantId(speaker->kind) && Flag_Get(FLAG_AI_MOTIONS_OFF))
            return;
        BattleUnit_PlayVoice(speaker, voice, arg);
    }
}

#undef ONE_VOICE
#undef TWO_VOICES
#undef BY_STORY

#undef ONE_VOICE
#undef TWO_VOICES
#undef BY_STORY

void Battle_DrawPhase(Battle *battle)
{
    switch (battle->phase) {
    case 0:
        return;
    case 1:
        Battle_DrawVs(battle);
        return;
    case 2:
        Battle_DrawPhase2(battle);
        return;
    case 3:
        Battle_DrawPhase3(battle);
        return;
    case 4:
        Battle_DrawPhase4(battle);
        return;
    case 5:
        Battle_DrawPhase5(battle);
        return;
    case 6:
        Battle_DrawPhase6(battle);
        return;
    case 7:
        Battle_DrawPhase7(battle);
        return;
    case 8:
        Battle_DrawPhase8(battle);
        return;
    case 9:
        Battle_DrawPhase9(battle);
        break;
    }
}

void BattleGlobals_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void Battle_DrawPhase2(Battle *battle)
{
    if (g_BattlePhase2Arg == 0) {
        return;
    }
    Battle_DrawPhase4(battle);
}
