#include "game/ref.h"
#include "game/addr.h"
#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_camera.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/cam_bank_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/vec3_funcs.h"
#include "game/camera_globals.h"
#include "game/battle_unit.h"
#include "game/camera_funcs.h"
#include "game/game_camera.h"
#include "game/actor_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/chara_ids.h"
#include "game/battle_effect_funcs.h"
#include "game/field_map_funcs.h"
#include "game/flag_funcs.h"
#include "game/prim_filter_funcs.h"
#include "game/battle_fade_globals.h"
#include "game/save.h"
#include "game/libc_funcs.h"
#include "game/vfpu_funcs.h"

void BattleUnit_QueueHit(BattleUnit *owner, int frame, int sound, int bone, int effect, int critSound, int critBone,
    int critEffect, int extra)
{
    PendingEntry item;
    item.owner = owner;
    item.frame = frame;
    item.sounds[0] = sound;
    item.bones[0] = bone;
    item.effects[0] = effect;
    item.sounds[1] = critSound;
    item.bones[1] = critBone;
    item.effects[1] = critEffect;
    item.extra = extra;
    owner->pendingEntries.push_back(item);
}

void BattleUnit_QueueSkillHit(
    BattleUnit *unit, int frame, int sound, int bone, int effect, int action, int addsEffect, unsigned char applies)
{
    UnitMessage message;
    UnitMessageVec zero;
    zero.x = 0;
    zero.y = 0;
    zero.z = 0;
    message.position = zero;
    message.mode = 0;
    message.frame = frame;
    message.source = (Addr)unit;
    message.sound = sound;
    message.bone = bone;
    message.effect = effect;
    message.addsEffect = addsEffect;
    message.action = action;
    message.applies = applies;
    if (frame <= 0) {
        *(UnitMessage *)&unit->skillHitFrame = message;
        Battle *battle = Battle_Get();
        if (battle)
            Battle_ApplySkillHit(battle, unit);
    } else
        unit->messages.push_back(message);
    Battle *battle = Battle_Get();
    if (battle) {
        int i;
        int *cmds = battle->actions;
        int effect = battle->actionIdx[cmds];
        if (effect == 9 || effect == 10) {
            if (!Battle_IsSkillClashFor(unit->side, 0)) {
                i = unit->foe->side;
                int *helpKinds = battle->helpKinds;
                if (frame < helpKinds[i])
                    battle->helpKinds[i] = frame;
            }
        } else if (effect == 11 || effect == 12) {
            if (!Battle_IsSkillClashFor(unit->side, 1)) {
                i = unit->foe->side;
                int *helpKinds = battle->helpKinds;
                if (frame - 0x89 < helpKinds[i])
                    battle->helpKinds[i] = frame - 0x89;
            }
        }
    }
}

void BattleUnit_QueueShot(BattleUnit *unit, int frame, int id, int priority, int cond, int playsCamAnim)
{
    if (frame < 0 || priority < 0)
        return;
    UnitShotEvent it;
    it.frame = frame;
    it.id = id;
    it.priority = priority;
    it.cond = cond;
    it.playsCamAnim = playsCamAnim;
    unit->shotEvents.push_back(it);
}

int BattleUnit_RunShotEvents(BattleUnit *unit)
{
    if (unit && unit->shotEvents.size()) {
        List<UnitShotEvent>::iterator it;
        it = unit->shotEvents.begin();
        while (it != unit->shotEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitShotEvent e = *it;
                BattleUnit_StartShot(unit, e.id, e.priority, e.cond, e.playsCamAnim);
                it = unit->shotEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

inline void Set(GameCamera *self, Addr id, bool camAnimLoop, const Vec3W &pos, float ang)
{
    GameCamera_SetMode(self, 12, 0);
    self->camAnim = id;
    self->camAnimTime = 0.0f;
    self->camAnimPaused = false;
    self->camAnimLoop = camAnimLoop;
    self->moveTarget = pos;
    self->moveYaw = ang;
    self->moveScale = 1.0f;
    self->flags |= CAMERA_DIRTY;
}

int BattleUnit_StartShot(BattleUnit *unit, int id, int priority, int cond, int playsCamAnim)
{
    Battle *battle = (Battle_Get());
    if (battle) {
        int action = battle->GetAction(battle->actionIdx);
        if ((action == 0xB || action == 0xC) &&
            ((action == 0xB && unit->side == 0) || (action == 0xC && unit->side == 1)))
            return 0;
    }
    int current = g_Camera->shotPriority;
    int happens = BattleUnit_CheckCond(unit, cond);
    if (current == -1 || current >= priority) {
        if (happens) {
            g_Camera->shotPriority = priority;
            if (playsCamAnim) {
                Pos3 dir;
                Pos3 pos(0.0f, 0.0f, 1.0f);
                GameCamera *camera = g_Camera;
                Addr camAnim = (Addr)CamBank_Find((CamBank *)AS_POINTER(unit->camBank), id);
                BattleUnit_GetForward(unit, (Vec3 *)&dir);
                Set(camera, camAnim, false, *(Vec3W *)&unit->position, Vec3_YawDiff(&pos, &dir));
                if (unit->side >= 2)
                    BattleUnit_SetTurnTarget(unit, 0, 0);
            } else {
                Battle *battle = (Battle_Get());
                if (battle) {
                    if (id != -1) {
                        BattleCameraShot shot = battle->camera->shots[id];
                        if (shot.freezeFrames > 0) {
                            battle->freezeFrames = shot.freezeFrames;
                            battle->timeFlags |= BATTLE_TIME_FROZEN;
                            int delay = shot.delay;
                            int side = unit->side;
                            battle->nextShotDelay = delay;
                            battle->nextShotId = id;
                            battle->nextShotUnit = side;
                        } else {
                            battle->shotUnit = unit;
                            if (id >= 0) {
                                GameCamera_SetMode(g_Camera, 7, 0);
                                GameCamera_StartShot(g_Camera, id);
                            } else {
                                GameCamera_SetMode(g_Camera, 2, 0);
                                GameCamera_SetViewMode(g_Camera, 1, 1);
                                GameCamera_SetBattleMode(g_Camera, 3);
                            }
                        }
                    } else {
                        GameCamera_SetMode(g_Camera, 2, 0);
                        GameCamera_SetViewMode(g_Camera, 1, 1);
                        GameCamera_SetBattleMode(g_Camera, 3);
                    }
                }
            }
        }
    }
    return happens;
}

void BattleUnit_QueueShake(
    BattleUnit *owner, int frame, int mode, int duration, float strengthX, float strengthY, int cond)
{
    if (frame < 0) {
        return;
    }

    UnitShakeEvent item;
    item.frame = frame;
    item.mode = mode;
    item.duration = duration;
    item.strengthX = strengthX;
    item.strengthY = strengthY;
    item.cond = cond;
    owner->shakeEvents.push_back(item);
}

int BattleUnit_RunShakeEvents(BattleUnit *unit)
{
    if (unit->shakeEvents.size()) {
        List<UnitShakeEvent>::iterator it;
        it = unit->shakeEvents.begin();
        while (it != unit->shakeEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitShakeEvent e = *it;
                BattleUnit_StartShake(unit, e.mode, e.duration, e.strengthX, e.strengthY, e.cond);
                it = unit->shakeEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

struct O;

int BattleUnit_StartShake(BattleUnit *unit, int mode, int duration, float strengthX, float strengthY, int cond)
{
    int happens;
    if (!Battle_Get())
        return 0;
    happens = BattleUnit_CheckCond(unit, cond);
    if (happens)
        GameCamera_StartShake(g_Camera, mode, duration, strengthX, strengthY);
    return happens;
}

void BattleUnit_QueueShow(BattleUnit *owner, int frame, unsigned char shows, int group, int cond)
{
    if (frame < 0) {
        return;
    }
    if (group < 0) {
        return;
    }
    if (group >= 6) {
        return;
    }

    UnitShowEvent item;
    item.frame = frame;
    item.shows = shows;
    item.group = group;
    item.cond = cond;
    owner->showEvents.push_back(item);
}

int BattleUnit_RunShowEvents(BattleUnit *unit)
{
    if (unit->showEvents.size()) {
        List<UnitShowEvent>::iterator it;
        it = unit->showEvents.begin();
        while (it != unit->showEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitShowEvent e = *it;
                BattleUnit_Show(unit, e.shows, e.group, e.cond);
                it = unit->showEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_Show(BattleUnit *unit, unsigned char shows, int group, int cond)
{
    int happens = BattleUnit_CheckCond(unit, cond);
    if (happens) {
        if (group == 0) {
            unit->visible = shows;
        } else {
            REF(BattleUnit) entries[4];
            int i = 0;
            do {
                entries[i] = 0;
                ++i;
            } while (i < 4);
            BattleUnit_GetTargets(unit, group, entries);
            int j = 0;
            REF(BattleUnit) *cursor = entries;
            do {
                BattleUnit *entry = *cursor;
                if (entry) {
                    if (entry == unit) {
                        unit->visible = shows;
                    } else {
                        BattleUnit_Show(entry, shows, 0, 0);
                    }
                }
                ++j;
                ++cursor;
            } while (j < 4);
        }
    }
    return happens;
}

void BattleUnit_QueueFreeze(BattleUnit *owner, int frame, int freezeFrames, int cond)
{
    if (frame < 0 || freezeFrames <= 0) {
        return;
    }

    UnitFreezeEvent item;
    item.frame = frame;
    item.freezeFrames = freezeFrames;
    item.cond = cond;
    owner->freezeEvents.push_back(item);
}

int BattleUnit_RunFreezeEvents(BattleUnit *unit)
{
    if (unit->freezeEvents.size()) {
        List<UnitFreezeEvent>::iterator it;
        it = unit->freezeEvents.begin();
        while (it != unit->freezeEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitFreezeEvent e = *it;
                BattleUnit_StartFreeze(unit, e.freezeFrames, e.cond);
                it = unit->freezeEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_StartFreeze(BattleUnit *unit, int freezeFrames, int cond)
{
    if (freezeFrames <= 0) {
        return 0;
    }
    Battle *battle = Battle_Get();
    if (battle == 0) {
        return 0;
    }
    int happens = BattleUnit_CheckCond(unit, cond);
    if (happens != 0) {
        battle->freezeFrames = freezeFrames;
        battle->timeFlags = (battle->timeFlags | BATTLE_TIME_FROZEN);
        return happens;
    }
    return happens;
}

void BattleUnit_QueueSlow(BattleUnit *owner, int frame, int slowFrames, int slowRate, int cond)
{
    if (frame < 0 || slowFrames <= 0) {
        return;
    }

    UnitSlowEvent item;
    item.frame = frame;
    item.slowFrames = slowFrames;
    item.slowRate = slowRate;
    item.cond = cond;
    owner->slowEvents.push_back(item);
}

int BattleUnit_RunSlowEvents(BattleUnit *unit)
{
    if (unit->slowEvents.size()) {
        List<UnitSlowEvent>::iterator it;
        it = unit->slowEvents.begin();
        while (it != unit->slowEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitSlowEvent e = *it;
                BattleUnit_StartSlow(unit, e.slowFrames, e.slowRate, e.cond);
                it = unit->slowEvents.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}

int BattleUnit_StartSlow(BattleUnit *unit, int slowFrames, int slowRate, int cond)
{
    if (slowFrames <= 0) {
        return 0;
    }
    int happens = BattleUnit_CheckCond(unit, cond);
    if (happens != 0) {
        Battle *battle = Battle_Get();
        if (battle == 0) {
            return happens;
        }
        battle->slowFrames = slowFrames;
        battle->timeFlags = (battle->timeFlags | BATTLE_TIME_SLOW);
        battle->slowRate = slowRate;
        return happens;
    }
    return happens;
}

void BattleUnit_QueueEffect(BattleUnit *owner, int frame, int id, int target, int cond, int flags, int mode, int slot)
{
    if ((frame | target) < 0) {
        return;
    }

    UnitEffectEvent item;
    item.frame = frame;
    item.id = id;
    item.target = target;
    item.cond = cond;
    item.flags = flags;
    item.mode = mode;
    item.slot = slot;
    item.kind = 0;
    owner->effectEvents.push_back(item);
    if (frame == owner->frame) {
        BattleUnit_RunEffectEvents(owner);
    }
}

void BattleUnit_QueueEffectAt(BattleUnit *owner, int frame, int id, int cond, int flags, float x, float y, float z)
{
    if (frame < 0) {
        return;
    }

    UnitEffectEvent item;
    item.frame = frame;
    item.id = id;
    item.target = -1;
    item.cond = cond;
    item.flags = flags;
    item.mode = -1;
    item.slot = 0;
    item.x = x;
    item.y = y;
    item.z = z;
    item.kind = 0;
    owner->effectEvents.push_back(item);
    if (frame == owner->frame) {
        BattleUnit_RunEffectEvents(owner);
    }
}

void BattleUnit_QueueEffectDelete(BattleUnit *owner, int frame, int id, int slot, int cond)
{
    if (frame < 0) {
        return;
    }

    UnitEffectEvent item;
    item.frame = frame;
    item.id = id;
    item.cond = cond;
    item.slot = slot;
    item.kind = 1;
    owner->effectEvents.push_back(item);
    if (frame == owner->frame) {
        BattleUnit_RunEffectEvents(owner);
    }
}

int BattleUnit_DeleteEffectIf(BattleUnit *unit, int id, int cond)
{
    int result = BattleUnit_CheckCond(unit, cond);
    if (result == 0) {
        return result;
    }
    BattleUnit_DeleteEffectById(unit, id);
    return result;
}

void BattleUnit_QueueRoll(BattleUnit *owner, int frame, float roll, unsigned int frames, int cond)
{
    if ((int)(frames | frame) < 0) {
        return;
    }

    UnitRollEvent item;
    item.frame = frame;
    item.roll = roll;
    item.frames = frames;
    item.cond = cond;
    owner->rollEvents.push_back(item);
}

int BattleUnit_RunRollEvents(BattleUnit *unit)
{
    if (unit->rollEvents.size()) {
        List<UnitRollEvent>::iterator it;
        it = unit->rollEvents.begin();
        while (it != unit->rollEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitRollEvent e = *it;
                BattleUnit_StartRoll(unit, e.roll, e.frames, e.cond);
                it = unit->rollEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_StartRoll(BattleUnit *unit, float roll, int frames, int cond)
{
    if (frames < 0 || !Battle_Get())
        return 0;
    int applies = BattleUnit_CheckCond(unit, cond);
    if (applies) {
        if (frames == 0)
            GameCamera_SetRoll(g_Camera, roll);
        else
            GameCamera_StartRollStep(g_Camera, frames, roll);
    }
    return applies;
}

void BattleUnit_QueueFov(BattleUnit *owner, int frame, float fov, unsigned int frames, int cond)
{
    if ((int)(frames | frame) < 0) {
        return;
    }

    UnitFovEvent item;
    item.frame = frame;
    item.fov = fov;
    item.frames = frames;
    item.cond = cond;
    owner->fovEvents.push_back(item);
}

int BattleUnit_RunFovEvents(BattleUnit *unit)
{
    if (unit->fovEvents.size()) {
        List<UnitFovEvent>::iterator it;
        it = unit->fovEvents.begin();
        while (it != unit->fovEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitFovEvent e = *it;
                BattleUnit_StartFov(unit, e.fov, e.frames, e.cond);
                it = unit->fovEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_StartFov(BattleUnit *unit, float fov, int frames, int cond)
{
    int result = 0;
    if (frames < 0)
        return 0;
    if (BattleUnit_CheckCond(unit, cond)) {
        if (frames == 0)
            GameCamera_SetFov(g_Camera, fov);
        else
            GameCamera_StartFovStep(g_Camera, frames, fov);
    }
    return result;
}

void BattleUnit_QueueNear(BattleUnit *unit, int frame, float distance, int cond)
{
    if (frame < 0 || distance < 0.0f)
        return;
    UnitNearEvent it;
    it.frame = frame;
    it.distance = distance;
    it.cond = cond;
    unit->nearEvents.push_back(it);
}

int BattleUnit_RunNearEvents(BattleUnit *unit)
{
    if (unit->nearEvents.size()) {
        List<UnitNearEvent>::iterator it;
        it = unit->nearEvents.begin();
        while (it != unit->nearEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitNearEvent e = *it;
                BattleUnit_SetNear(unit, e.cond, e.distance);
                it = unit->nearEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_SetNear(BattleUnit *unit, int cond, float value)
{
    int ret = 0;
    if (BattleUnit_CheckCond(unit, cond)) {
        Camera_SetNear(&g_Camera->camera, value);
    }
    return ret;
}

void BattleUnit_QueueFar(BattleUnit *unit, int frame, float distance, int cond)
{
    if (frame < 0 || distance < 0.0f)
        return;
    UnitFarEvent it;
    it.frame = frame;
    it.distance = distance;
    it.cond = cond;
    unit->farEvents.push_back(it);
}

int BattleUnit_RunFarEvents(BattleUnit *unit)
{
    if (unit->farEvents.size()) {
        List<UnitFarEvent>::iterator it;
        it = unit->farEvents.begin();
        while (it != unit->farEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitFarEvent e = *it;
                BattleUnit_SetFar(unit, e.cond, e.distance);
                it = unit->farEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_SetFar(BattleUnit *unit, int cond, float value)
{
    int ret = 0;
    if (BattleUnit_CheckCond(unit, cond)) {
        Camera_SetFar(&g_Camera->camera, value);
    }
    return ret;
}

void BattleUnit_QueueHands(BattleUnit *unit, int frame, int hand, int pose, int cond)
{
    if (frame < 0 || hand < 0 || pose < 0)
        return;
    UnitHandEvent it;
    it.frame = frame;
    it.hand = hand;
    it.pose = pose;
    it.cond = cond;
    unit->handEvents.push_back(it);
}

int BattleUnit_RunHandEvents(BattleUnit *unit)
{
    if (unit->handEvents.size()) {
        List<UnitHandEvent>::iterator it;
        it = unit->handEvents.begin();
        while (it != unit->handEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitHandEvent e = *it;
                BattleUnit_SetHands(unit, e.hand, e.pose, e.cond);
                it = unit->handEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_SetHands(BattleUnit *unit, int hand, int pose, int cond)
{
    int which = hand;
    if ((pose | which) >= 0 && BattleUnit_CheckCond(unit, cond))
        Actor_SetHands(unit->actor, hand, pose, 0);
    return 0;
}

void BattleUnit_QueueWeapon(BattleUnit *unit, int frame, int weapon, int shows, int cond)
{
    if (frame < 0 || weapon < 0 || shows < 0)
        return;
    UnitWeaponEvent it;
    it.frame = frame;
    it.weapon = weapon;
    it.shows = shows;
    it.cond = cond;
    unit->weaponEvents.push_back(it);
}

int BattleUnit_RunWeaponEvents(BattleUnit *unit)
{
    if (unit->weaponEvents.size()) {
        List<UnitWeaponEvent>::iterator it;
        it = unit->weaponEvents.begin();
        while (it != unit->weaponEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitWeaponEvent e = *it;
                BattleUnit_ShowWeapon(unit, e.weapon, e.shows, e.cond);
                it = unit->weaponEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_ShowWeapon(BattleUnit *unit, int weapon, int show, int cond)
{
    if (weapon >= 0 && show >= 0 && BattleUnit_CheckCond(unit, cond))
        Actor_ShowWeapon(unit->actor, weapon, show);
    return 0;
}

void BattleUnit_QueueFace(BattleUnit *unit, int frame, int kind, int cond)
{
    if (frame < 0 || kind < 0)
        return;
    UnitFaceEvent it;
    it.frame = frame;
    it.face = kind;
    it.cond = cond;
    unit->faceEvents.push_back(it);
}

int BattleUnit_RunFaceEvents(BattleUnit *unit)
{
    if (unit->faceEvents.size()) {
        List<UnitFaceEvent>::iterator it;
        it = unit->faceEvents.begin();
        while (it != unit->faceEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitFaceEvent e = *it;
                BattleUnit_SelectFace(unit, e.face, e.cond);
                it = unit->faceEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_SelectFace(BattleUnit *unit, int face, int cond)
{
    if (unit == 0) {
        return 0;
    }
    if (face < 0) {
        return 0;
    }
    int result = BattleUnit_CheckCond(unit, cond);
    if (result == 0) {
        return 0;
    }
    Actor_SelectFace(unit->actor, face);
    return 0;
}

void BattleUnit_QueueBlink(BattleUnit *unit, int frame, int mode, int cond)
{
    if (frame < 0 || mode < 0)
        return;
    UnitBlinkEvent it;
    it.frame = frame;
    it.mode = mode;
    it.cond = cond;
    unit->blinkEvents.push_back(it);
}

int BattleUnit_RunBlinkEvents(BattleUnit *unit)
{
    if (unit->blinkEvents.size()) {
        List<UnitBlinkEvent>::iterator it;
        it = unit->blinkEvents.begin();
        while (it != unit->blinkEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitBlinkEvent e = *it;
                BattleUnit_SetBlinkMode(unit, e.mode, e.cond);
                it = unit->blinkEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_SetBlinkMode(BattleUnit *unit, int mode, int cond)
{
    if (mode < 0) {
        return 0;
    }
    int happens = BattleUnit_CheckCond(unit, cond);
    if (happens == 0) {
        return 0;
    }
    Actor_SetBlinkMode(unit->actor, mode);
    return 0;
}

void BattleUnit_QueueDamageNumber(BattleUnit *unit, int frame, int kind, int x, int y, int cond)
{
    if (frame < 0 || kind < 0)
        return;
    UnitDamageNumberEvent it;
    it.frame = frame;
    it.kind = kind;
    it.x = x;
    it.y = y;
    it.cond = cond;
    unit->damageNumberEvents.push_back(it);
}

int BattleUnit_RunDamageNumberEvents(BattleUnit *unit)
{
    if (unit->damageNumberEvents.size()) {
        List<UnitDamageNumberEvent>::iterator it;
        it = unit->damageNumberEvents.begin();
        while (it != unit->damageNumberEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitDamageNumberEvent e = *it;
                BattleUnit_ShowDamageNumber(unit, e.kind, e.x, e.y, e.cond);
                it = unit->damageNumberEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

inline bool IsActionEvenOrBlocked(int *unitFlags)
{
    return (*unitFlags & 8) || (*unitFlags & 0x10);
}

int BattleUnit_ShowDamageNumber(BattleUnit *unit, int kind, int x, int y, int cond)
{
    if (kind >= 0 && BattleUnit_CheckCond(unit, cond)) {
        if (!((unit->kind == 0x17 || unit->kind == 0x19 || unit->kind == 0x16) && unit->state == 0x1F) &&
            !((unit->kind == CHARA_ELIZABETH || unit->kind == CHARA_ELIZABETH_2 ||
                  unit->kind == CHARA_ELIZABETH_PARTNER) &&
                unit->state == 0x1B) &&
            !(unit->kind == 0x17 && unit->state == 0x1F) &&
            !(unit->kind == CHARA_SABER && (unit->state == 0x1A || unit->state == 0x1B)) &&
            !(unit->kind == CHARA_GILGAMESH && unit->state == 0x19) &&
            !(unit->kind == CHARA_BB && unit->state == 0x1F)) {
            Battle *battle = Battle_Get();
            if (battle)
                BattleHud_ShowDamage(battle->hud, unit->side, unit->damageTotal, kind, x, y, unit->hitFlags);
        }
        Battle *battle = Battle_Get();
        if (battle && !IsActionEvenOrBlocked(battle->unitFlags))
            BattleHud_ShowActionHelp(battle->hud, unit);
    }
    return 0;
}

void BattleUnit_QueueField(BattleUnit *unit, int frame, int slot, int cond)
{
    if (frame < 0)
        return;
    UnitFieldEvent it;
    it.frame = frame;
    it.slot = slot;
    it.cond = cond;
    unit->fieldEvents.push_back(it);
}

int BattleUnit_RunFieldEvents(BattleUnit *unit)
{
    if (unit->fieldEvents.size()) {
        List<UnitFieldEvent>::iterator it;
        it = unit->fieldEvents.begin();
        while (it != unit->fieldEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitFieldEvent e = *it;
                BattleUnit_ChangeField(unit, e.slot, e.cond);
                it = unit->fieldEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_ChangeField(BattleUnit *unit, int slot, int cond)
{
    if (BattleUnit_CheckCond(unit, cond)) {
        Battle *current = Battle_Get();
        if (current) {
            int baseSlot = BattleEffect_GetBaseFieldSlot();
            int newSlot = slot;
            if (slot == -1)
                newSlot = baseSlot;
            int shownSlot = newSlot;
            int oldSlot = BattleEffect_GetFieldSlot();
            BattleEffect_SetFieldSlot(shownSlot);
            if (BattleEffect_GetFieldSlot() != 3) {
                if ((newSlot == 1 || newSlot == 2) && slot != -1) {
                    int turns = 3;
                    if (unit->kind == CHARA_CASTER || unit->kind == CHARA_CASTER_3)
                        turns = 1;
                    current->houguFieldTurns = turns;
                    if (unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) {
                        unit->chargeLevel = 10;
                        if (unit->GetKind() == CHARA_ARCHER_3 && unit->side == 1) {
                            Battle *battle = Battle_Get();
                            if (battle)
                                battle->timeFlags |= BATTLE_FOE_ARCHER_USED_HOUGU;
                        }
                    }
                    if (unit->HasEffect(0, 0x19))
                        unit->ClearEffect(0, 0x19);
                    if (unit->foe) {
                        if (unit->foe->chargeLevel >= 10) {
                            unit->foe->chargeLevel = 0;
                            if (unit->side == 0) {
                                Battle *battle = Battle_Get();
                                if (battle)
                                    battle->timeFlags |= BATTLE_FOE_CHARGE_BROKEN;
                            }
                        }
                        if (unit->foe->HasEffect(0, 0x1B))
                            unit->foe->ClearEffect(0, 0x1B);
                    }
                }
                void *field = (void *)BattleEffect_GetField(shownSlot);
                if (field)
                    FieldMap_RestoreBloom((FieldMap *)field);
                Battle_BindFieldTint(current);
                if (slot != -1) {
                    if (unit->side == 0 && newSlot == 1)
                        BattleEffect_SetBaseFieldSlot(0);
                    else if (unit->side == 1 && newSlot == 2)
                        BattleEffect_SetBaseFieldSlot(0);
                }
            } else
                BattleEffect_SetBaseFieldSlot(oldSlot);
        }
    }
    return 0;
}

void BattleUnit_QueueScreenFade(BattleUnit *unit, int frame, int from, int to, int length, int mode, int cond)
{
    if (frame < 0)
        return;
    UnitScreenFadeEvent it;
    it.frame = frame;
    it.from = from;
    it.to = to;
    it.length = length;
    it.mode = mode;
    it.cond = cond;
    unit->screenFadeEvents.push_back(it);
}

int BattleUnit_RunScreenFadeEvents(BattleUnit *unit)
{
    if (unit->screenFadeEvents.size()) {
        List<UnitScreenFadeEvent>::iterator it;
        it = unit->screenFadeEvents.begin();
        while (it != unit->screenFadeEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitScreenFadeEvent e = *it;
                BattleUnit_StartScreenFade(unit, e.from, e.to, e.length, e.mode, e.cond);
                it = unit->screenFadeEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_StartScreenFade(BattleUnit *unit, int from, int to, int length, int mode, int cond)
{
    Battle *battle = Battle_Get();
    if (battle) {
        int action = Battle_CurAction(battle);
        if (action == 11 || action == 12) {
            if (action == 11 && unit->side == 0)
                return 0;
            if (action == 12 && unit->side == 1)
                return 0;
        }
    }
    if (!BattleUnit_CheckCond(unit, cond))
        return 0;
    if (!g_BattleFadeEffect)
        return 0;
    if (mode == 0) {
        g_BattleFadeEffect->time = 0;
        g_BattleFadeEffect->length = length;
        g_BattleFadeEffect->from = from;
        g_BattleFadeEffect->to = to;
        g_BattleFadeEffect->blend = -1;
    } else if (mode == 1) {
        PrimFilter_SetFlags(2);
        g_BattleFadeEffect->time = 0;
        g_BattleFadeEffect->length = length;
        g_BattleFadeEffect->from = -1;
        g_BattleFadeEffect->to = 0xFFFFFF;
        g_BattleFadeEffect->blend = 0x10003;
    }
    return 0;
}

void BattleUnit_QueueHold(BattleUnit *unit, int frame, int value, int group, int cond)
{
    if (frame < 0)
        return;
    UnitHoldEvent it;
    it.frame = frame;
    it.value = value;
    it.group = group;
    it.cond = cond;
    unit->holdEvents.push_back(it);
}

int BattleUnit_RunHoldEvents(BattleUnit *unit)
{
    if (unit->holdEvents.size()) {
        List<UnitHoldEvent>::iterator it;
        it = unit->holdEvents.begin();
        while (it != unit->holdEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitHoldEvent e = *it;
                BattleUnit_Hold(unit, e.value, e.group, e.cond);
                it = unit->holdEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_Hold(BattleUnit *unit, int value, int group, int cond)
{
    int happens = BattleUnit_CheckCond(unit, cond);
    if (happens) {
        if (group == 0) {
            unit->held = value;
        } else {
            REF(BattleUnit) entries[4];
            int i = 0;
            do {
                entries[i] = 0;
                ++i;
            } while (i < 4);
            BattleUnit_GetTargets(unit, group, entries);
            int j = 0;
            REF(BattleUnit) *cursor = entries;
            do {
                BattleUnit *entry = *cursor;
                if (entry) {
                    if (entry == unit) {
                        unit->held = value;
                    } else {
                        volatile int savedIndex = j;
                        BattleUnit_Hold(entry, value, 0, 0);
                        j = savedIndex;
                    }
                }
                ++j;
                ++cursor;
            } while (j < 4);
        }
    }
    return 0;
}

void BattleUnit_QueueFieldFade(BattleUnit *unit, int frame, int mode, int unusedValue, int frames)
{
    if (frame < 0)
        return;
    UnitFieldFadeEvent it;
    it.frame = frame;
    it.mode = mode;
    it.unusedValue = unusedValue;
    it.frames = frames;
    unit->fieldFadeEvents.push_back(it);
}

int BattleUnit_RunFieldFadeEvents(BattleUnit *unit)
{
    if (unit->fieldFadeEvents.size()) {
        List<UnitFieldFadeEvent>::iterator it;
        it = unit->fieldFadeEvents.begin();
        while (it != unit->fieldFadeEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitFieldFadeEvent e = *it;
                BattleUnit_StartFieldFade(unit, e.mode, e.frames, 0);
                it = unit->fieldFadeEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_StartFieldFade(BattleUnit *unit, int mode, int frames, int cond)
{
    Battle *battle = Battle_Get();
    if (!battle) {
        return 0;
    }
    {
        int action = Battle_CurAction(battle);
        if (action == 11 || action == 12) {
            if (action == 11 && unit->side == 0) {
                return 0;
            }
            if (action == 12 && unit->side == 1) {
                return 0;
            }
        }
    }
    if (!BattleUnit_CheckCond(unit, cond)) {
        return 0;
    }
    for (int i = 0; i < 3; i++) {
        void *field = (void *)BattleEffect_GetField(i);
        if (field) {
            if (mode == 0)
                FieldMap_FadeDark((unsigned int *)field, frames);
            else if (mode == 1)
                FieldMap_FadeBack((unsigned int *)field, frames);
        }
    }
    return 0;
}

void BattleUnit_QueueFade(BattleUnit *unit, int frame, int frames, int fadesIn, int cond)
{
    if (frame < 0)
        return;
    UnitFadeEvent it;
    it.frame = frame;
    it.frames = frames;
    it.fadesIn = fadesIn;
    it.cond = cond;
    unit->fadeEvents.push_back(it);
}

int BattleUnit_RunFadeEvents(BattleUnit *unit)
{
    if (unit->fadeEvents.size()) {
        List<UnitFadeEvent>::iterator it;
        it = unit->fadeEvents.begin();
        while (it != unit->fadeEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitFadeEvent e = *it;
                BattleUnit_FadeIf(unit, e.frames, e.fadesIn, e.cond);
                it = unit->fadeEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_FadeIf(BattleUnit *unit, int frames, int fadesIn, int cond)
{
    int result = BattleUnit_CheckCond(unit, cond);
    if (result == 0) {
        return 0;
    }
    BattleUnit_StartFade(unit, ((fadesIn != 0) & 0xFF), frames);
    return 0;
}

void BattleUnit_QueueActionVoice(BattleUnit *unit, int frame, int mode, int cond)
{
    if (frame < 0)
        return;
    UnitActionVoiceEvent it;
    it.frame = frame;
    it.mode = mode;
    it.cond = cond;
    unit->actionVoiceEvents.push_back(it);
}

int BattleUnit_RunActionVoiceEvents(BattleUnit *unit)
{
    if (unit->actionVoiceEvents.size()) {
        List<UnitActionVoiceEvent>::iterator it;
        it = unit->actionVoiceEvents.begin();
        while (it != unit->actionVoiceEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitActionVoiceEvent e = *it;
                BattleUnit_ActionVoiceIf(unit, e.mode, e.cond);
                it = unit->actionVoiceEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_ActionVoiceIf(BattleUnit *unit, int mode, int cond)
{
    int happens = BattleUnit_CheckCond(unit, cond);
    if (happens == 0) {
        return 0;
    }
    BattleUnit_PlayActionVoice(unit, mode);
    return 0;
}

void BattleUnit_QueueMove(BattleUnit *owner, int frame, int mode, int kind, int cond, float x, float y, float z)
{
    if (frame < 0) {
        return;
    }

    UnitMoveEvent item;
    item.frame = frame;
    item.mode = mode;
    item.kind = kind;
    item.x = x;
    item.y = y;
    item.z = z;
    item.cond = cond;
    owner->moveEvents.push_back(item);
}

int BattleUnit_RunMoveEvents(BattleUnit *unit)
{
    if (unit->moveEvents.size()) {
        List<UnitMoveEvent>::iterator it;
        it = unit->moveEvents.begin();
        while (it != unit->moveEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitMoveEvent e = *it;
                BattleUnit_MoveTo(unit, e.mode, e.kind, e.cond, e.x, e.y, e.z);
                it = unit->moveEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

inline int RoleOf(const BattleUnit *battleUnit)
{
    return battleUnit->role;
}

inline BattleUnit *FoeOf(const BattleUnit *battleUnit)
{
    return battleUnit->foe;
}

struct MoveToBattle {
    char p[0xF4];
    REF(BattleUnit) side[2];
    char q[0x228];
    int actionIdx;
    char r[0xE0];
    int actions[1];

    int At(int i)
    {
        int *t = actions;
        return t[i];
    }

    BattleUnit *Side(int i)
    {
        REF(BattleUnit) *t = side;
        return t[i];
    }
};

inline void Normalize(Pos3 &out, const Pos3 &vec)
{
    Pos3 pos;
    Vfpu_Vec3Normalize(&pos, &vec);
    out.x = pos.x;
    out.y = pos.y;
    out.z = pos.z;
}

inline void Scale(Pos3 &out, const Pos3 &vec, float factor)
{
    Pos3 pos;
    Vfpu_Vec3Scale(&pos, &vec, factor);
    out.x = pos.x;
    out.y = pos.y;
    out.z = pos.z;
}

inline void Add(Pos3 &out, const Pos3 &a, const Pos3 &other)
{
    Pos3 sum, raw;
    const Pos3 *second = &other;
    Vfpu_Vec3Add(&raw, &a, second);
    sum.x = raw.x;
    sum.y = raw.y;
    sum.z = raw.z;
    out = sum;
}

int BattleUnit_MoveTo(BattleUnit *unit, int mode, int kind, int cond, float x, float y, float z)
{
    MoveToBattle *battle = (MoveToBattle *)Battle_Get();
    if (battle) {
        int action = battle->At(battle->actionIdx);
        if ((action == 0xB || action == 0xC) &&
            ((action == 0xB && unit->side == 0) || (action == 0xC && unit->side == 1)))
            return 0;
    }
    if (!BattleUnit_CheckCond(unit, cond))
        return 0;
    if (!battle)
        return 0;
    if (mode == 0) {
        if (kind == 0) {
            Pos3 target(x, y, z);
            (*(Pos3 *)&unit->position) = target;
            BattleUnit_Update(unit);
        } else if (kind == 2) {
            Pos3 forward, offset, side, axis, direction, pos;
            BattleUnit_GetForward((BattleUnit *)unit, (Vec3 *)&forward);
            Normalize(direction, forward);
            Pos3 *directionPtr = &direction;
            pos.x = unit->position.x;
            pos.y = unit->position.y;
            pos.z = unit->position.z;
            Pos3 *posPtr = &pos, *sidePtr = &side;
            Normalize(axis, *directionPtr);
            Vec3_RotateY((Vec3 *)sidePtr, (Vec3 *)&axis, 1.5707964f);
            Scale(offset, *sidePtr, x);
            Add(pos, *posPtr, offset);
            Scale(axis, *directionPtr, z);
            Add(pos, *posPtr, axis);
            pos.y += y;
            int role = RoleOf(unit);
            if (role == 1) {
                BattleUnit *master = unit->master;
                if (master) {
                    (*(Pos3 *)&master->position) = pos;
                    BattleUnit_Update(master);
                }
            } else if (role == 2) {
                BattleUnit *servant = unit->servant;
                if (servant) {
                    (*(Pos3 *)&servant->position) = pos;
                    BattleUnit_Update(servant);
                }
            }
        } else if (kind == 1) {
            Pos3 forward, offset, side, axis, direction, pos;
            BattleUnit_GetForward((BattleUnit *)unit, (Vec3 *)&forward);
            Normalize(direction, forward);
            Pos3 *directionPtr = &direction;
            pos.x = unit->position.x;
            pos.y = unit->position.y;
            pos.z = unit->position.z;
            Pos3 *posPtr = &pos, *sidePtr = &side;
            Normalize(axis, *directionPtr);
            Vec3_RotateY((Vec3 *)sidePtr, (Vec3 *)&axis, 1.5707964f);
            Scale(offset, *sidePtr, x);
            Add(pos, *posPtr, offset);
            Scale(axis, *directionPtr, z);
            Add(pos, *posPtr, axis);
            pos.y += y;
            (*(Pos3 *)&FoeOf(unit)->position) = pos;
            BattleUnit_Update(unit->foe);
        }
    } else if (mode == 1 || mode == 2) {
        Pos3 firstPos, secondPos;
        Battle_GetBasePositions((Battle *)battle, mode != 1, (UnitPosition *)&firstPos, (UnitPosition *)&secondPos);
        Pos3 *firstPtr = &firstPos, *secondPtr = &secondPos;
        REF(BattleUnit) *units = battle->side;
        (*(Pos3 *)&units[0]->position) = *firstPtr;
        (*(Pos3 *)&units[1]->position) = *secondPtr;
        BattleUnit_Update(units[0]);
        BattleUnit_Update(units[1]);
    }
    return 0;
}

void BattleUnit_QueueZoom(BattleUnit *owner, int frame, int mode, float amount, int frames, int cond)
{
    if (!owner || frame < 0) {
        return;
    }

    UnitZoomEvent item;
    item.frame = frame;
    item.mode = mode;
    item.amount = amount;
    item.frames = frames;
    item.cond = cond;
    owner->zoomEvents.push_back(item);
}

int BattleUnit_RunZoomEvents(BattleUnit *unit)
{
    if (unit->zoomEvents.size()) {
        List<UnitZoomEvent>::iterator it;
        it = unit->zoomEvents.begin();
        while (it != unit->zoomEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitZoomEvent e = *it;
                BattleUnit_SetZoom(unit, e.mode, e.amount, e.frames, e.cond);
                it = unit->zoomEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

void BattleUnit_SetZoom(BattleUnit *unit, int mode, float amount, int frames, int cond)
{
    if (BattleUnit_CheckCond(unit, cond)) {
        g_GameState.screenParams[4] = mode;
        g_GameState.screenParams[6] = frames;
        g_GameState.screenParams[5] = (int)amount;
    }
}

void BattleUnit_QueueShift(BattleUnit *owner, int frame, int red, int green, int blue, int cond)
{
    if (frame < 0) {
        return;
    }

    UnitShiftEvent item;
    item.frame = frame;
    item.red = red;
    item.green = green;
    item.blue = blue;
    item.cond = cond;
    owner->shiftEvents.push_back(item);
}

int BattleUnit_RunShiftEvents(BattleUnit *unit)
{
    if (unit->shiftEvents.size()) {
        List<UnitShiftEvent>::iterator it;
        it = unit->shiftEvents.begin();
        while (it != unit->shiftEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitShiftEvent e = *it;
                BattleUnit_SetShift(unit, e.red, e.green, e.blue, e.cond);
                it = unit->shiftEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_SetShift(BattleUnit *unit, int red, int green, int blue, int cond)
{
    int result = BattleUnit_CheckCond(unit, cond);
    if (result == 0) {
        return result;
    }
    g_GameState.screenParams[7] = red;
    g_GameState.screenParams[8] = green;
    // Original bug: blue is never used, the second value gets green as well.
    g_GameState.screenParams[9] = green;
    return result;
}

void BattleUnit_QueueBloom(BattleUnit *unit, int frame, int first, int second, int third, int fourth, int cond)
{
    if (frame < 0)
        return;
    UnitBloomEvent it;
    it.frame = frame;
    it.first = first;
    it.second = second;
    it.third = third;
    it.fourth = fourth;
    it.cond = cond;
    unit->bloomEvents.push_back(it);
}

int BattleUnit_RunBloomEvents(BattleUnit *unit)
{
    if (unit->bloomEvents.size()) {
        List<UnitBloomEvent>::iterator it = unit->bloomEvents.begin();
        while (it != unit->bloomEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitBloomEvent e = *it;
                BattleUnit_SetBloom(unit, e.first, e.second, e.third, e.fourth, e.cond);
                it = unit->bloomEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_SetBloom(BattleUnit *unit, int first, int second, int third, int fourth, int cond)
{
    int happens = BattleUnit_CheckCond(unit, cond);
    if (happens == 0) {
        return 0;
    }
    g_GameState.screenParams[0] = first;
    g_GameState.screenParams[1] = second;
    g_GameState.screenParams[2] = third;
    g_GameState.screenParams[3] = fourth;
    return 1;
}

void BattleUnit_QueueText(BattleUnit *owner, int frame, const char *text, int frames, int cond)
{
    if (frame < 0) {
        return;
    }

    UnitTextEvent item;
    item.frame = frame;
    strcpy(item.text, text);
    item.frames = frames;
    item.cond = cond;
    owner->textEvents.push_back(item);
}

int BattleUnit_RunTextEvents(BattleUnit *owner)
{
    if (owner->textEvents.size()) {
        List<UnitTextEvent>::iterator it = owner->textEvents.begin();
        while (it != owner->textEvents.end()) {
            if ((*it).frame == owner->frame) {
                UnitTextEvent event = *it;
                BattleUnit_ShowText(owner, (Addr)event.text, event.frames, event.cond);
                it = owner->textEvents.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}

int BattleUnit_ShowText(BattleUnit *unit, Addr text, int frames, int cond)
{
    if (BattleUnit_CheckCond(unit, cond)) {
        BattleHud *hud = Battle_GetHud();
        if (hud)
            BattleHud_ShowText(hud, text, frames);
        return 1;
    }
    return 0;
}

void BattleUnit_QueuePropShow(BattleUnit *owner, int frame, unsigned char shows, int group, int cond)
{
    if (frame < 0) {
        return;
    }

    UnitPropShowEvent item;
    item.frame = frame;
    item.shows = shows;
    item.group = group;
    item.cond = cond;
    owner->propShowEvents.push_back(item);
}

int BattleUnit_RunPropShowEvents(BattleUnit *unit)
{
    if (unit->propShowEvents.size()) {
        List<UnitPropShowEvent>::iterator it = unit->propShowEvents.begin();
        while (it != unit->propShowEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitPropShowEvent e = *it;
                BattleUnit_ShowProp(unit, e.shows, e.group, e.cond);
                it = unit->propShowEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_ShowProp(BattleUnit *unit, unsigned char shows, int group, int cond)
{
    int happens = BattleUnit_CheckCond(unit, cond);
    if (happens) {
        if (group == 0) {
            unit->propVisible = shows;
        } else {
            REF(BattleUnit) entries[4];
            int i = 0;
            do {
                entries[i] = 0;
                ++i;
            } while (i < 4);
            BattleUnit_GetTargets(unit, group, entries);
            int j = 0;
            REF(BattleUnit) *cursor = entries;
            do {
                BattleUnit *entry = *cursor;
                if (entry) {
                    if (entry == unit) {
                        unit->propVisible = shows;
                    } else {
                        BattleUnit_ShowProp(entry, shows, 0, 0);
                    }
                }
                ++j;
                ++cursor;
            } while (j < 4);
        }
        return 1;
    }
    return 0;
}

int BattleUnit_RunEffectEvents(BattleUnit *owner)
{
    if (owner->effectEvents.size()) {
        List<UnitEffectEvent>::iterator it;
        it = owner->effectEvents.begin();
        while (it != owner->effectEvents.end()) {
            if (it->frame == owner->frame) {
                UnitEffectEvent e = *it;
                if (!e.kind) {
                    if (!e.slot) {
                        if (e.target >= 0)
                            BattleUnit_StartEffect(owner, e.id, e.target, e.flags, e.mode, e.cond);
                        else
                            BattleUnit_StartEffectAt(owner, e.id, e.flags, e.cond, e.x, e.y, e.z);
                    } else if (e.slot == 1 && owner->foe) {
                        if (e.target >= 0)
                            BattleUnit_StartEffect(owner->foe, e.id, e.target, e.flags, e.mode, e.cond);
                        else
                            BattleUnit_StartEffectAt(owner->foe, e.id, e.flags, e.cond, e.x, e.y, e.z);
                    } else if (e.slot == 2 && owner->master) {
                        if (e.target >= 0)
                            BattleUnit_StartEffect(owner->master, e.id, e.target, e.flags, e.mode, e.cond);
                        else
                            BattleUnit_StartEffectAt(owner->master, e.id, e.flags, e.cond, e.x, e.y, e.z);
                    }
                } else {
                    if (!e.slot)
                        BattleUnit_DeleteEffectIf(owner, e.id, e.cond);
                    else if (e.slot == 1 && owner->foe)
                        BattleUnit_DeleteEffectIf(owner->foe, e.id, e.cond);
                    else if (e.slot == 2 && owner->master)
                        BattleUnit_DeleteEffectIf(owner->master, e.id, e.cond);
                }
                it = owner->effectEvents.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}
