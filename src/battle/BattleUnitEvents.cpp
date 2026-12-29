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

void BattleUnit_QueueHit(BattleUnit *owner, int id, int a0, int b0, int c0, int a1, int b1, int c1, int extra)
{
    PendingEntry item;
    item.owner = owner;
    item.id = id;
    item.first[0] = a0;
    item.second[0] = b0;
    item.third[0] = c0;
    item.first[1] = a1;
    item.second[1] = b1;
    item.third[1] = c1;
    item.extra = extra;
    owner->pendingEntries.push_back(item);
}

void BattleUnit_QueueSkillHit(BattleUnit *unit, int kind, int a, int b, int c, int d, int e, unsigned char f)
{
    UnitMessage m;
    UnitMessageVec z;
    z.x = 0;
    z.y = 0;
    z.z = 0;
    m.position = z;
    m.mode = 0;
    m.frame = kind;
    m.source = (int)unit;
    m.sound = a;
    m.bone = b;
    m.effect = c;
    m.addsEffect = e;
    m.action = d;
    m.applies = f;
    if (kind <= 0) {
        *(UnitMessage *)&unit->skillHitFrame = m;
        Battle *bt = Battle_Get();
        if (bt)
            Battle_ApplySkillHit(bt, unit);
    } else
        unit->messages.push_back(m);
    Battle *bt = Battle_Get();
    if (bt) {
        int i;
        int *cmds = bt->actions;
        int c = bt->actionIdx[cmds];
        if (c == 9 || c == 10) {
            if (!Battle_IsSkillClashFor(unit->side, 0)) {
                i = unit->foe->side;
                int *v = bt->helpKinds;
                if (kind < v[i])
                    bt->helpKinds[i] = kind;
            }
        } else if (c == 11 || c == 12) {
            if (!Battle_IsSkillClashFor(unit->side, 1)) {
                i = unit->foe->side;
                int *v = bt->helpKinds;
                if (kind - 0x89 < v[i])
                    bt->helpKinds[i] = kind - 0x89;
            }
        }
    }
}

void BattleUnit_QueueShot(BattleUnit *unit, int a, int b, int c, int d, int e)
{
    if (a < 0 || c < 0)
        return;
    UnitCameraEvent it;
    it.frame = a;
    it.a = b;
    it.b = c;
    it.c = d;
    it.cond = e;
    unit->cameraEvents.push_back(it);
}

int BattleUnit_RunShotEvents(BattleUnit *unit)
{
    if (unit && unit->cameraEvents.size()) {
        List<UnitCameraEvent>::iterator it;
        it = unit->cameraEvents.begin();
        while (it != unit->cameraEvents.end()) {
            if ((*it).frame == unit->frame) {
                UnitCameraEvent e = *it;
                BattleUnit_StartShot(unit, e.a, e.b, e.c, e.cond);
                it = unit->cameraEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

struct BattleUnitView : BattleUnit {
    int Model() const { return camBank; }

    int Mot(int k) { return (int)CamBank_Find((CamBank *)camBank, k); }
};

struct BattleView : Battle {
    void Mark(int a, int b, int c)
    {
        nextShotDelay = a;
        nextShotId = b;
        nextShotUnit = c;
    }

    int Kind(int i)
    {
        int *p = actions;
        return p[i];
    }
};

struct StartShotCamera {
    char p[0x48];
    int flags;
    char q[0x3F4];
    int shotPriority;
    char r[0x114];
    float camAnimTime;
    int camAnim;
    bool camAnimPaused, camAnimLoop;
    char t[0xE];
    Vec3W moveTarget;
    float moveYaw, moveScale;

    void Set(int id, bool a, const Vec3W &pos, float ang)
    {
        GameCamera_SetMode((GameCamera *)this, 12, 0);
        camAnim = id;
        camAnimTime = 0.0f;
        camAnimPaused = false;
        camAnimLoop = a;
        moveTarget = pos;
        moveYaw = ang;
        moveScale = 1.0f;
        flags |= 0x20;
    }
};

int BattleUnit_StartShot(BattleUnit *unit, int id, int pri, int c, int d)
{
    BattleView *battle = ((BattleView *)Battle_Get());
    if (battle) {
        int k = battle->Kind(battle->actionIdx);
        if ((k == 0xB || k == 0xC) && ((k == 0xB && unit->side == 0) || (k == 0xC && unit->side == 1)))
            return 0;
    }
    int cur = ((StartShotCamera *)g_Camera)->shotPriority;
    int r = BattleUnit_CheckCond((BattleUnitView *)unit, c);
    if (cur == -1 || cur >= pri) {
        if (r) {
            ((StartShotCamera *)g_Camera)->shotPriority = pri;
            if (d) {
                Pos3 dir;
                Pos3 v(0.0f, 0.0f, 1.0f);
                StartShotCamera *cam = ((StartShotCamera *)g_Camera);
                int n = (int)CamBank_Find((CamBank *)unit->camBank, id);
                BattleUnit_GetForward((BattleUnitView *)unit, (Vec3 *)&dir);
                cam->Set(n, false, *(Vec3W *)&unit->position, Vec3_YawDiff(&v, &dir));
                if (unit->side >= 2)
                    BattleUnit_SetTurnTarget((BattleUnitView *)unit, 0, 0);
            } else {
                BattleView *battle = ((BattleView *)Battle_Get());
                if (battle) {
                    if (id != -1) {
                        BattleCameraShot rec = battle->camera->shots[id];
                        if (rec.freezeFrames > 0) {
                            battle->freezeFrames = rec.freezeFrames;
                            battle->timeFlags |= 1;
                            int t = rec.delay;
                            int sd = unit->side;
                            battle->nextShotDelay = t;
                            battle->nextShotId = id;
                            battle->nextShotUnit = sd;
                        } else {
                            battle->shotUnit = unit;
                            if (id >= 0) {
                                GameCamera_SetMode((GameCamera *)((StartShotCamera *)g_Camera), 7, 0);
                                GameCamera_StartShot((GameCamera *)((StartShotCamera *)g_Camera), id);
                            } else {
                                GameCamera_SetMode((GameCamera *)((StartShotCamera *)g_Camera), 2, 0);
                                GameCamera_SetViewMode((GameCamera *)((StartShotCamera *)g_Camera), 1, 1);
                                GameCamera_SetBattleMode((GameCamera *)((StartShotCamera *)g_Camera), 3);
                            }
                        }
                    } else {
                        GameCamera_SetMode((GameCamera *)((StartShotCamera *)g_Camera), 2, 0);
                        GameCamera_SetViewMode((GameCamera *)((StartShotCamera *)g_Camera), 1, 1);
                        GameCamera_SetBattleMode((GameCamera *)((StartShotCamera *)g_Camera), 3);
                    }
                }
            }
        }
    }
    return r;
}

void BattleUnit_QueueShake(BattleUnit *owner, int index, int value, int extra, float first, float second, int flags)
{
    if (index < 0) {
        return;
    }

    UnitEvent11DC item;
    item.frame = index;
    item.a = value;
    item.b = extra;
    item.x = first;
    item.y = second;
    item.cond = flags;
    owner->events11DC.push_back(item);
}

int BattleUnit_RunShakeEvents(BattleUnit *unit)
{
    if (unit->events11DC.size()) {
        List<UnitEvent11DC>::iterator it;
        it = unit->events11DC.begin();
        while (it != unit->events11DC.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11DC e = *it;
                BattleUnit_StartShake(unit, e.a, e.b, e.x, e.y, e.cond);
                it = unit->events11DC.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

struct O;

int BattleUnit_StartShake(BattleUnit *unit, int mode, int duration, float c, float d, int cond)
{
    int r;
    if (!Battle_Get())
        return 0;
    r = BattleUnit_CheckCond((BattleUnit *)((O *)unit), cond);
    if (r)
        GameCamera_StartShake(g_Camera, mode, duration, c, d);
    return r;
}

void BattleUnit_QueueShow(BattleUnit *owner, int index, unsigned char enabled, int kind, int extra)
{
    if (index < 0) {
        return;
    }
    if (kind < 0) {
        return;
    }
    if (kind >= 6) {
        return;
    }

    UnitEvent11E0 item;
    item.frame = index;
    item.a = enabled;
    item.b = kind;
    item.cond = extra;
    owner->events11E0.push_back(item);
}

int BattleUnit_RunShowEvents(BattleUnit *unit)
{
    if (unit->events11E0.size()) {
        List<UnitEvent11E0>::iterator it;
        it = unit->events11E0.begin();
        while (it != unit->events11E0.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11E0 e = *it;
                BattleUnit_Show(unit, e.a, e.b, e.cond);
                it = unit->events11E0.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_Show(BattleUnit *state, unsigned char value, int group, int kind)
{
    int ready = BattleUnit_CheckCond(state, kind);
    if (ready) {
        if (group == 0) {
            state->visible = value;
        } else {
            BattleUnit *entries[4];
            int i = 0;
            do {
                entries[i] = 0;
                ++i;
            } while (i < 4);
            BattleUnit_GetTargets(state, group, entries);
            int j = 0;
            BattleUnit **cursor = entries;
            do {
                BattleUnit *entry = *cursor;
                if (entry) {
                    if (entry == state) {
                        state->visible = value;
                    } else {
                        BattleUnit_Show(entry, value, 0, 0);
                    }
                }
                ++j;
                ++cursor;
            } while (j < 4);
        }
    }
    return ready;
}

void BattleUnit_QueueFreeze(BattleUnit *owner, int index, int count, int extra)
{
    if (index < 0 || count <= 0) {
        return;
    }

    UnitEvent11E8 item;
    item.frame = index;
    item.b = count;
    item.cond = extra;
    owner->events11E8.push_back(item);
}

int BattleUnit_RunFreezeEvents(BattleUnit *unit)
{
    if (unit->events11E8.size()) {
        List<UnitEvent11E8>::iterator it;
        it = unit->events11E8.begin();
        while (it != unit->events11E8.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11E8 e = *it;
                BattleUnit_StartFreeze(unit, e.b, e.cond);
                it = unit->events11E8.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_StartFreeze(BattleUnit *unit, int freezeFrames, int p2)
{
    if (freezeFrames <= 0) {
        return 0;
    }
    Battle *r0 = Battle_Get();
    if (r0 == 0) {
        return 0;
    }
    int r1 = BattleUnit_CheckCond(unit, p2);
    if (r1 != 0) {
        r0->freezeFrames = freezeFrames;
        r0->timeFlags = (r0->timeFlags | 1);
        return r1;
    }
    return r1;
}

void BattleUnit_QueueSlow(BattleUnit *owner, int index, int count, int value, int extra)
{
    if (index < 0 || count <= 0) {
        return;
    }

    UnitEvent11EC item;
    item.frame = index;
    item.a = count;
    item.b = value;
    item.cond = extra;
    owner->events11EC.push_back(item);
}

int BattleUnit_RunSlowEvents(BattleUnit *unit)
{
    if (unit->events11EC.size()) {
        List<UnitEvent11EC>::iterator it;
        it = unit->events11EC.begin();
        while (it != unit->events11EC.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11EC e = *it;
                BattleUnit_StartSlow(unit, e.a, e.b, e.cond);
                it = unit->events11EC.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}

int BattleUnit_StartSlow(BattleUnit *unit, int slowFrames, int slowRate, int p3)
{
    if (slowFrames <= 0) {
        return 0;
    }
    int r0 = BattleUnit_CheckCond(unit, p3);
    if (r0 != 0) {
        Battle *r1 = Battle_Get();
        if (r1 == 0) {
            return r0;
        }
        r1->slowFrames = slowFrames;
        r1->timeFlags = (r1->timeFlags | 2);
        r1->slowRate = slowRate;
        return r0;
    }
    return r0;
}

void BattleUnit_QueueEffect(
    BattleUnit *owner, int index, int value, int target, int extra, int flags, int mode, int state)
{
    if ((index | target) < 0) {
        return;
    }

    UnitEffectEvent item;
    item.frame = index;
    item.id = value;
    item.target = target;
    item.cond = extra;
    item.flags = flags;
    item.mode = mode;
    item.slot = state;
    item.kind = 0;
    owner->effectEvents.push_back(item);
    if (index == owner->frame) {
        BattleUnit_RunEffectEvents(owner);
    }
}

void BattleUnit_QueueEffectAt(BattleUnit *owner, int index, int value, int extra, int flags, float x, float y, float z)
{
    if (index < 0) {
        return;
    }

    UnitEffectEvent item;
    item.frame = index;
    item.id = value;
    item.target = -1;
    item.cond = extra;
    item.flags = flags;
    item.mode = -1;
    item.slot = 0;
    item.x = x;
    item.y = y;
    item.z = z;
    item.kind = 0;
    owner->effectEvents.push_back(item);
    if (index == owner->frame) {
        BattleUnit_RunEffectEvents(owner);
    }
}

void BattleUnit_QueueEffectDelete(BattleUnit *owner, int index, int value, int state, int extra)
{
    if (index < 0) {
        return;
    }

    UnitEffectEvent item;
    item.frame = index;
    item.id = value;
    item.cond = extra;
    item.slot = state;
    item.kind = 1;
    owner->effectEvents.push_back(item);
    if (index == owner->frame) {
        BattleUnit_RunEffectEvents(owner);
    }
}

int BattleUnit_DeleteEffectIf(BattleUnit *unit, int p1, int p2)
{
    int result = BattleUnit_CheckCond(unit, p2);
    if (result == 0) {
        return result;
    }
    BattleUnit_DeleteEffectById(unit, p1);
    return result;
}

void BattleUnit_QueueRoll(BattleUnit *owner, int index, float amount, unsigned int value, int extra)
{
    if ((int)(value | index) < 0) {
        return;
    }

    UnitEvent11F4 item;
    item.frame = index;
    item.f = amount;
    item.b = value;
    item.cond = extra;
    owner->events11F4.push_back(item);
}

int BattleUnit_RunRollEvents(BattleUnit *unit)
{
    if (unit->events11F4.size()) {
        List<UnitEvent11F4>::iterator it;
        it = unit->events11F4.begin();
        while (it != unit->events11F4.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11F4 e = *it;
                BattleUnit_StartRoll(unit, e.f, e.b, e.cond);
                it = unit->events11F4.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_StartRoll(BattleUnit *unit, float roll, int rollFrames, int param_4)
{
    int iVar1;

    if ((rollFrames < 0) || (iVar1 = (int)Battle_Get(), iVar1 == 0)) {
        return 0;
    }
    iVar1 = BattleUnit_CheckCond(unit, param_4);
    if (iVar1 != 0) {
        if (rollFrames == 0) {
            GameCamera_SetRoll((GameCamera *)g_Camera, roll);
        } else {
            GameCamera_StartRollStep((GameCamera *)g_Camera, rollFrames, roll);
        }
    }
    return iVar1;
}

void BattleUnit_QueueFov(BattleUnit *owner, int index, float amount, unsigned int value, int extra)
{
    if ((int)(value | index) < 0) {
        return;
    }

    UnitEvent11F8 item;
    item.frame = index;
    item.f = amount;
    item.b = value;
    item.cond = extra;
    owner->events11F8.push_back(item);
}

int BattleUnit_RunFovEvents(BattleUnit *unit)
{
    if (unit->events11F8.size()) {
        List<UnitEvent11F8>::iterator it;
        it = unit->events11F8.begin();
        while (it != unit->events11F8.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11F8 e = *it;
                BattleUnit_StartFov(unit, e.f, e.b, e.cond);
                it = unit->events11F8.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

unsigned int BattleUnit_StartFov(BattleUnit *unit, float fov, int fovFrames, int param_4)
{
    int iVar1;
    int new_var;
    new_var = 0;
    if (fovFrames < 0) {
        return 0;
    }
    iVar1 = BattleUnit_CheckCond(unit, param_4);
    if (iVar1 != 0) {
        if (fovFrames == 0) {
            GameCamera_SetFov((GameCamera *)g_Camera, fov);
        } else {
            GameCamera_StartFovStep((GameCamera *)g_Camera, fovFrames, fov);
        }
    }
    return new_var;
}

void BattleUnit_QueueNear(BattleUnit *unit, int frame, float f, int cond)
{
    if (frame < 0 || f < 0.0f)
        return;
    UnitEvent11FC it;
    it.frame = frame;
    it.f = f;
    it.cond = cond;
    unit->events11FC.push_back(it);
}

int BattleUnit_RunNearEvents(BattleUnit *unit)
{
    if (unit->events11FC.size()) {
        List<UnitEvent11FC>::iterator it;
        it = unit->events11FC.begin();
        while (it != unit->events11FC.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent11FC e = *it;
                BattleUnit_SetNear(unit, e.cond, e.f);
                it = unit->events11FC.erase(it);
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

void BattleUnit_QueueFar(BattleUnit *unit, int frame, float f, int cond)
{
    if (frame < 0 || f < 0.0f)
        return;
    UnitEvent1200 it;
    it.frame = frame;
    it.f = f;
    it.cond = cond;
    unit->events1200.push_back(it);
}

int BattleUnit_RunFarEvents(BattleUnit *unit)
{
    if (unit->events1200.size()) {
        List<UnitEvent1200>::iterator it;
        it = unit->events1200.begin();
        while (it != unit->events1200.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1200 e = *it;
                BattleUnit_SetFar(unit, e.cond, e.f);
                it = unit->events1200.erase(it);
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

void BattleUnit_QueueHands(BattleUnit *unit, int a, int b, int c, int d)
{
    if (a < 0 || b < 0 || c < 0)
        return;
    UnitHandEvent it;
    it.frame = a;
    it.a = b;
    it.b = c;
    it.cond = d;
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
                BattleUnit_SetHands(unit, e.a, e.b, e.cond);
                it = unit->handEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_SetHands(BattleUnit *battleUnit, int arg1, int arg2, int arg3)
{
    int *unit = (int *)battleUnit;
    int new_var;
    new_var = arg1;
    if (((arg2 | new_var) >= 0) && (BattleUnit_CheckCond((BattleUnit *)unit, arg3) != 0)) {
        Actor_SetHands((Actor *)*unit, arg1, arg2, 0);
    }
    return 0;
}

void BattleUnit_QueueWeapon(BattleUnit *unit, int a, int b, int c, int d)
{
    if (a < 0 || b < 0 || c < 0)
        return;
    UnitWeaponEvent it;
    it.frame = a;
    it.a = b;
    it.b = c;
    it.cond = d;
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
                BattleUnit_ShowWeapon(unit, e.a, e.b, e.cond);
                it = unit->weaponEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_ShowWeapon(BattleUnit *battleUnit, int arg1, int arg2, int arg3)
{
    int *unit = (int *)battleUnit;
    int new_var;
    new_var = arg1;
    if (((arg2 | new_var) >= 0) && (BattleUnit_CheckCond((BattleUnit *)unit, arg3) != 0)) {
        Actor_ShowWeapon((Actor *)*unit, arg1, arg2);
    }
    return 0;
}

void BattleUnit_QueueFace(BattleUnit *unit, int a, int b, int c)
{
    if (a < 0 || b < 0)
        return;
    UnitEvent120C it;
    it.frame = a;
    it.b = b;
    it.cond = c;
    unit->events120C.push_back(it);
}

int BattleUnit_RunFaceEvents(BattleUnit *unit)
{
    if (unit->events120C.size()) {
        List<UnitEvent120C>::iterator it;
        it = unit->events120C.begin();
        while (it != unit->events120C.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent120C e = *it;
                BattleUnit_SelectFace(unit, e.b, e.cond);
                it = unit->events120C.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_SelectFace(BattleUnit *unit, int p1, int p2)
{
    if (unit == 0) {
        return 0;
    }
    if (p1 < 0) {
        return 0;
    }
    int result = BattleUnit_CheckCond(unit, p2);
    if (result == 0) {
        return 0;
    }
    Actor_SelectFace(unit->actor, p1);
    return 0;
}

void BattleUnit_QueueBlink(BattleUnit *unit, int a, int b, int c)
{
    if (a < 0 || b < 0)
        return;
    UnitEvent1210 it;
    it.frame = a;
    it.b = b;
    it.cond = c;
    unit->events1210.push_back(it);
}

int BattleUnit_RunBlinkEvents(BattleUnit *unit)
{
    if (unit->events1210.size()) {
        List<UnitEvent1210>::iterator it;
        it = unit->events1210.begin();
        while (it != unit->events1210.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1210 e = *it;
                BattleUnit_SetBlinkMode(unit, e.b, e.cond);
                it = unit->events1210.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_SetBlinkMode(BattleUnit *unit, int hiMode, int p2)
{
    if (hiMode < 0) {
        return 0;
    }
    int result = BattleUnit_CheckCond(unit, p2);
    if (result == 0) {
        return 0;
    }
    Actor_SetBlinkMode(unit->actor, hiMode);
    return 0;
}

void BattleUnit_QueueDamageNumber(BattleUnit *unit, int a, int b, int c, int d, int e)
{
    if (a < 0 || b < 0)
        return;
    UnitEvent1214 it;
    it.frame = a;
    it.a = b;
    it.b = c;
    it.c = d;
    it.cond = e;
    unit->events1214.push_back(it);
}

int BattleUnit_RunDamageNumberEvents(BattleUnit *unit)
{
    if (unit->events1214.size()) {
        List<UnitEvent1214>::iterator it;
        it = unit->events1214.begin();
        while (it != unit->events1214.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1214 e = *it;
                BattleUnit_ShowDamageNumber(unit, e.a, e.b, e.c, e.cond);
                it = unit->events1214.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

inline bool Busy(int *f)
{
    return (*f & 8) || (*f & 0x10);
}

int BattleUnit_ShowDamageNumber(BattleUnit *unit, int a, int b, int c, int d)
{
    if (a >= 0 && BattleUnit_CheckCond(unit, d)) {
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
                BattleHud_ShowDamage(battle->hud, unit->side, unit->damageTotal, a, b, c, unit->hitFlags);
        }
        Battle *battle = Battle_Get();
        if (battle && !Busy(battle->unitFlags))
            BattleHud_ShowActionHelp(battle->hud, unit);
    }
    return 0;
}

void BattleUnit_QueueField(BattleUnit *unit, int frame, int b, int cond)
{
    if (frame < 0)
        return;
    UnitEvent1218 it;
    it.frame = frame;
    it.b = b;
    it.cond = cond;
    unit->events1218.push_back(it);
}

int BattleUnit_RunFieldEvents(BattleUnit *unit)
{
    if (unit->events1218.size()) {
        List<UnitEvent1218>::iterator it;
        it = unit->events1218.begin();
        while (it != unit->events1218.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1218 e = *it;
                BattleUnit_ChangeField(unit, e.b, e.cond);
                it = unit->events1218.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

struct ChangeFieldBattleUnitView : BattleUnit {
    int K() const { return kind; }

    bool Has(int i, int j)
    {
        int word, bit;
        Flag_Split(j, &word, &bit);
        EffectGroup *g = effects;
        return (g[i].flags[word] & (1 << bit)) != 0;
    }

    bool Any() const
    {
        for (int i = 0; i < 7; i++)
            for (int j = 0; j < 3; j++)
                if (effects[i].flags[j])
                    return true;
        return false;
    }

    void Clear(int i, int j)
    {
        int word, bit;
        Flag_Split(j, &word, &bit);
        effects[i].flags[word] &= ~(1 << bit);
        effectTurns[i][j] = 0;
        effectAmounts[i][j] = 0;
        effectTypes[i][j] = 0;
        effectIds[i][j] = 0;
    }
};

int BattleUnit_ChangeField(BattleUnit *unit, int a, int b)
{
    if (BattleUnit_CheckCond((ChangeFieldBattleUnitView *)unit, b)) {
        Battle *bt = Battle_Get();
        if (bt) {
            int cur = BattleEffect_GetBaseFieldSlot();
            int k = a;
            if (a == -1)
                k = cur;
            int kk = k;
            int old = BattleEffect_GetFieldSlot();
            BattleEffect_SetFieldSlot(kk);
            if (BattleEffect_GetFieldSlot() != 3) {
                if ((k == 1 || k == 2) && a != -1) {
                    int v = 3;
                    if (((ChangeFieldBattleUnitView *)unit)->kind == CHARA_CASTER ||
                        ((ChangeFieldBattleUnitView *)unit)->kind == CHARA_CASTER_3)
                        v = 1;
                    bt->houguFieldTurns = v;
                    if (((ChangeFieldBattleUnitView *)unit)->kind == CHARA_ARCHER ||
                        ((ChangeFieldBattleUnitView *)unit)->kind == CHARA_ARCHER_3) {
                        ((ChangeFieldBattleUnitView *)unit)->chargeLevel = 10;
                        if (((ChangeFieldBattleUnitView *)unit)->K() == CHARA_ARCHER_3 &&
                            ((ChangeFieldBattleUnitView *)unit)->side == 1) {
                            Battle *battle = Battle_Get();
                            if (battle)
                                battle->timeFlags |= 8;
                        }
                    }
                    if (((ChangeFieldBattleUnitView *)unit)->Has(0, 0x19))
                        ((ChangeFieldBattleUnitView *)unit)->Clear(0, 0x19);
                    if (((ChangeFieldBattleUnitView *)unit)->foe) {
                        if (((ChangeFieldBattleUnitView *)unit)->foe->chargeLevel >= 10) {
                            ((ChangeFieldBattleUnitView *)unit)->foe->chargeLevel = 0;
                            if (((ChangeFieldBattleUnitView *)unit)->side == 0) {
                                Battle *battle = Battle_Get();
                                if (battle)
                                    battle->timeFlags |= 0x10;
                            }
                        }
                        if (((ChangeFieldBattleUnitView *)((ChangeFieldBattleUnitView *)unit)->foe)->Has(0, 0x1B))
                            ((ChangeFieldBattleUnitView *)((ChangeFieldBattleUnitView *)unit)->foe)->Clear(0, 0x1B);
                    }
                }
                void *p = (void *)BattleEffect_GetField(kk);
                if (p)
                    FieldMap_RestoreBloom((FieldMap *)p);
                Battle_BindFieldTint(bt);
                if (a != -1) {
                    if (((ChangeFieldBattleUnitView *)unit)->side == 0 && k == 1)
                        BattleEffect_SetBaseFieldSlot(0);
                    else if (((ChangeFieldBattleUnitView *)unit)->side == 1 && k == 2)
                        BattleEffect_SetBaseFieldSlot(0);
                }
            } else
                BattleEffect_SetBaseFieldSlot(old);
        }
    }
    return 0;
}

void BattleUnit_QueueScreenFade(BattleUnit *unit, int frame, int b, int c, int d, int e, int cond)
{
    if (frame < 0)
        return;
    UnitEvent121C it;
    it.frame = frame;
    it.a = b;
    it.b = c;
    it.c = d;
    it.d = e;
    it.cond = cond;
    unit->events121C.push_back(it);
}

int BattleUnit_RunScreenFadeEvents(BattleUnit *unit)
{
    if (unit->events121C.size()) {
        List<UnitEvent121C>::iterator it;
        it = unit->events121C.begin();
        while (it != unit->events121C.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent121C e = *it;
                BattleUnit_StartScreenFade(unit, e.a, e.b, e.c, e.d, e.cond);
                it = unit->events121C.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

struct G {
    int length;
    int time;
    int from;
    int to;
    int color;
    int blend;
};

int BattleUnit_StartScreenFade(BattleUnit *unit, int a, int b, int c, int mode, int k)
{
    Battle *bt = Battle_Get();
    if (bt) {
        int act = Battle_CurAction(bt);
        if (act == 11 || act == 12) {
            if (act == 11 && unit->side == 0)
                return 0;
            if (act == 12 && unit->side == 1)
                return 0;
        }
    }
    if (!BattleUnit_CheckCond(unit, k))
        return 0;
    if (!((G *)g_BattleFadeEffect))
        return 0;
    if (mode == 0) {
        ((G *)g_BattleFadeEffect)->time = 0;
        ((G *)g_BattleFadeEffect)->length = c;
        ((G *)g_BattleFadeEffect)->from = a;
        ((G *)g_BattleFadeEffect)->to = b;
        ((G *)g_BattleFadeEffect)->blend = -1;
    } else if (mode == 1) {
        PrimFilter_SetFlags(2);
        ((G *)g_BattleFadeEffect)->time = 0;
        ((G *)g_BattleFadeEffect)->length = c;
        ((G *)g_BattleFadeEffect)->from = -1;
        ((G *)g_BattleFadeEffect)->to = 0xFFFFFF;
        ((G *)g_BattleFadeEffect)->blend = 0x10003;
    }
    return 0;
}

void BattleUnit_QueueHold(BattleUnit *unit, int frame, int b, int c, int cond)
{
    if (frame < 0)
        return;
    UnitEvent1220 it;
    it.frame = frame;
    it.a = b;
    it.b = c;
    it.cond = cond;
    unit->events1220.push_back(it);
}

int BattleUnit_RunHoldEvents(BattleUnit *unit)
{
    if (unit->events1220.size()) {
        List<UnitEvent1220>::iterator it;
        it = unit->events1220.begin();
        while (it != unit->events1220.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1220 e = *it;
                BattleUnit_Hold(unit, e.a, e.b, e.cond);
                it = unit->events1220.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_Hold(BattleUnit *state, int value, int group, int kind)
{
    int ready = BattleUnit_CheckCond(state, kind);
    if (ready) {
        if (group == 0) {
            state->held = value;
        } else {
            BattleUnit *entries[4];
            int i = 0;
            do {
                entries[i] = 0;
                ++i;
            } while (i < 4);
            BattleUnit_GetTargets(state, group, entries);
            int j = 0;
            BattleUnit **cursor = entries;
            do {
                BattleUnit *entry = *cursor;
                if (entry) {
                    if (entry == state) {
                        state->held = value;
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

void BattleUnit_QueueFieldFade(BattleUnit *unit, int frame, int b, int c, int d)
{
    if (frame < 0)
        return;
    UnitEvent1224 it;
    it.frame = frame;
    it.a = b;
    it.b = c;
    it.c = d;
    unit->events1224.push_back(it);
}

int BattleUnit_RunFieldFadeEvents(BattleUnit *unit)
{
    if (unit->events1224.size()) {
        List<UnitEvent1224>::iterator it;
        it = unit->events1224.begin();
        while (it != unit->events1224.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1224 e = *it;
                BattleUnit_StartFieldFade(unit, e.a, e.c, 0);
                it = unit->events1224.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_StartFieldFade(BattleUnit *unit, int a, int b, int c)
{
    Battle *bt = Battle_Get();
    if (!bt) {
        return 0;
    }
    {
        int act = Battle_CurAction(bt);
        if (act == 11 || act == 12) {
            if (act == 11 && unit->side == 0) {
                return 0;
            }
            if (act == 12 && unit->side == 1) {
                return 0;
            }
        }
    }
    if (!BattleUnit_CheckCond(unit, c)) {
        return 0;
    }
    for (int i = 0; i < 3; i++) {
        void *x = (void *)BattleEffect_GetField(i);
        if (x) {
            if (a == 0)
                FieldMap_FadeDark((unsigned int *)x, b);
            else if (a == 1)
                FieldMap_FadeBack((unsigned int *)x, b);
        }
    }
    return 0;
}

void BattleUnit_QueueFade(BattleUnit *unit, int frame, int b, int c, int cond)
{
    if (frame < 0)
        return;
    UnitEvent1228 it;
    it.frame = frame;
    it.a = b;
    it.b = c;
    it.cond = cond;
    unit->events1228.push_back(it);
}

int BattleUnit_RunFadeEvents(BattleUnit *unit)
{
    if (unit->events1228.size()) {
        List<UnitEvent1228>::iterator it;
        it = unit->events1228.begin();
        while (it != unit->events1228.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1228 e = *it;
                BattleUnit_FadeIf(unit, e.a, e.b, e.cond);
                it = unit->events1228.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_FadeIf(BattleUnit *unit, int p1, int p2, int p3)
{
    int result = BattleUnit_CheckCond(unit, p3);
    if (result == 0) {
        return 0;
    }
    BattleUnit_StartFade(unit, ((p2 != 0) & 0xFF), p1);
    return 0;
}

void BattleUnit_QueueActionVoice(BattleUnit *unit, int frame, int b, int cond)
{
    if (frame < 0)
        return;
    UnitEvent122C it;
    it.frame = frame;
    it.b = b;
    it.cond = cond;
    unit->events122C.push_back(it);
}

int BattleUnit_RunActionVoiceEvents(BattleUnit *unit)
{
    if (unit->events122C.size()) {
        List<UnitEvent122C>::iterator it;
        it = unit->events122C.begin();
        while (it != unit->events122C.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent122C e = *it;
                BattleUnit_ActionVoiceIf(unit, e.b, e.cond);
                it = unit->events122C.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_ActionVoiceIf(BattleUnit *unit, int mode, int p2)
{
    int result = BattleUnit_CheckCond(unit, p2);
    if (result == 0) {
        return 0;
    }
    BattleUnit_PlayActionVoice(unit, mode);
    return 0;
}

void BattleUnit_QueueMove(BattleUnit *owner, int index, int value, int extra, int flags, float x, float y, float z)
{
    if (index < 0) {
        return;
    }

    UnitMoveEvent item;
    item.frame = index;
    item.a = value;
    item.b = extra;
    item.x = x;
    item.y = y;
    item.z = z;
    item.cond = flags;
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
                BattleUnit_MoveTo((Unit *)unit, e.a, e.b, e.cond, e.x, e.y, e.z);
                it = unit->moveEvents.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

struct Unit {
    int actor;
    Unit *foe, *master, *servant;
    int prop, side, kind, charaId, state;
    char p[0xC];
    Pos3 pos;

    void SetP(const Pos3 &v) { pos = v; }

    int K() const { return state; }

    Unit *F4() const { return foe; }
};

struct MoveToBattle {
    char p[0xF4];
    Unit *side[2];
    char q[0x228];
    int actionIdx;
    char r[0xE0];
    int actions[1];

    int At(int i)
    {
        int *t = actions;
        return t[i];
    }

    Unit *Side(int i)
    {
        Unit **t = side;
        return t[i];
    }
};

inline void Normalize(Pos3 &d, const Pos3 &a)
{
    Pos3 t;
    Vfpu_Vec3Normalize(&t, &a);
    d.x = t.x;
    d.y = t.y;
    d.z = t.z;
}

inline void Scale(Pos3 &d, const Pos3 &a, float k)
{
    Pos3 t;
    Vfpu_Vec3Scale(&t, &a, k);
    d.x = t.x;
    d.y = t.y;
    d.z = t.z;
}

inline void Add(Pos3 &d, const Pos3 &a, const Pos3 &b)
{
    Pos3 r, t;
    const Pos3 *q = &b;
    Vfpu_Vec3Add(&t, &a, q);
    r.x = t.x;
    r.y = t.y;
    r.z = t.z;
    d = r;
}

int BattleUnit_MoveTo(Unit *unit, int mode, int kind, int id, float x, float y, float z)
{
    MoveToBattle *battle = (MoveToBattle *)Battle_Get();
    if (battle) {
        int k = battle->At(battle->actionIdx);
        if ((k == 0xB || k == 0xC) && ((k == 0xB && unit->side == 0) || (k == 0xC && unit->side == 1)))
            return 0;
    }
    if (!BattleUnit_CheckCond((BattleUnit *)unit, id))
        return 0;
    if (!battle)
        return 0;
    if (mode == 0) {
        if (kind == 0) {
            Pos3 p(x, y, z);
            unit->pos = p;
            BattleUnit_Update((BattleUnit *)unit);
        } else if (kind == 2) {
            Pos3 dir, off, side, n, fwd, pos;
            BattleUnit_GetForward((BattleUnit *)unit, (Vec3 *)&dir);
            Normalize(fwd, dir);
            Pos3 *pf = &fwd;
            pos.x = unit->pos.x;
            pos.y = unit->pos.y;
            pos.z = unit->pos.z;
            Pos3 *pp = &pos, *ps = &side;
            Normalize(n, *pf);
            Vec3_RotateY((Vec3 *)ps, (Vec3 *)&n, 1.5707964f);
            Scale(off, *ps, x);
            Add(pos, *pp, off);
            Scale(n, *pf, z);
            Add(pos, *pp, n);
            pos.y += y;
            int kk = unit->K();
            if (kk == 1) {
                Unit *master = unit->master;
                if (master) {
                    master->pos = pos;
                    BattleUnit_Update((BattleUnit *)master);
                }
            } else if (kk == 2) {
                Unit *servant = unit->servant;
                if (servant) {
                    servant->pos = pos;
                    BattleUnit_Update((BattleUnit *)servant);
                }
            }
        } else if (kind == 1) {
            Pos3 dir, off, side, n, fwd, pos;
            BattleUnit_GetForward((BattleUnit *)unit, (Vec3 *)&dir);
            Normalize(fwd, dir);
            Pos3 *pf = &fwd;
            pos.x = unit->pos.x;
            pos.y = unit->pos.y;
            pos.z = unit->pos.z;
            Pos3 *pp = &pos, *ps = &side;
            Normalize(n, *pf);
            Vec3_RotateY((Vec3 *)ps, (Vec3 *)&n, 1.5707964f);
            Scale(off, *ps, x);
            Add(pos, *pp, off);
            Scale(n, *pf, z);
            Add(pos, *pp, n);
            pos.y += y;
            unit->F4()->pos = pos;
            BattleUnit_Update((BattleUnit *)unit->foe);
        }
    } else if (mode == 1 || mode == 2) {
        Pos3 p0, p1;
        Battle_GetBasePositions((Battle *)battle, mode != 1, (UnitPosition *)&p0, (UnitPosition *)&p1);
        Pos3 *q0 = &p0, *q1 = &p1;
        Unit **sd = battle->side;
        sd[0]->pos = *q0;
        sd[1]->pos = *q1;
        BattleUnit_Update((BattleUnit *)sd[0]);
        BattleUnit_Update((BattleUnit *)sd[1]);
    }
    return 0;
}

void BattleUnit_QueueZoom(BattleUnit *owner, int index, int value, float amount, int extra, int flags)
{
    if (!owner || index < 0) {
        return;
    }

    UnitEvent1234 item;
    item.frame = index;
    item.a = value;
    item.f = amount;
    item.c = extra;
    item.cond = flags;
    owner->events1234.push_back(item);
}

int BattleUnit_RunZoomEvents(BattleUnit *unit)
{
    if (unit->events1234.size()) {
        List<UnitEvent1234>::iterator it;
        it = unit->events1234.begin();
        while (it != unit->events1234.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1234 e = *it;
                BattleUnit_SetZoom(unit, e.a, e.f, e.c, e.cond);
                it = unit->events1234.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

void BattleUnit_SetZoom(BattleUnit *arg_pad, int ev, float arg0, int arg2, int arg3)
{
    if (BattleUnit_CheckCond(arg_pad, arg3) != 0) {
        g_GameState.screenParams[4] = ev;
        g_GameState.screenParams[6] = arg2;
        g_GameState.screenParams[5] = (int)arg0;
    }
}

void BattleUnit_QueueShift(BattleUnit *owner, int index, int first, int second, int third, int extra)
{
    if (index < 0) {
        return;
    }

    UnitEvent1238 item;
    item.frame = index;
    item.a = first;
    item.b = second;
    item.c = third;
    item.cond = extra;
    owner->events1238.push_back(item);
}

int BattleUnit_RunShiftEvents(BattleUnit *unit)
{
    if (unit->events1238.size()) {
        List<UnitEvent1238>::iterator it;
        it = unit->events1238.begin();
        while (it != unit->events1238.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1238 e = *it;
                BattleUnit_SetShift(unit, e.a, e.b, e.c, e.cond);
                it = unit->events1238.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_SetShift(BattleUnit *unit, int ev, int p2, int p3, int p4)
{
    int result = BattleUnit_CheckCond(unit, p4);
    if (result == 0) {
        return result;
    }
    g_GameState.screenParams[7] = ev;
    g_GameState.screenParams[8] = p2;
    g_GameState.screenParams[9] = p2;
    return result;
}

void BattleUnit_QueueBloom(BattleUnit *unit, int frame, int b, int c, int d, int e, int cond)
{
    if (frame < 0)
        return;
    UnitEvent123C it;
    it.frame = frame;
    it.a = b;
    it.b = c;
    it.c = d;
    it.d = e;
    it.cond = cond;
    unit->events123C.push_back(it);
}

int BattleUnit_RunBloomEvents(BattleUnit *unit)
{
    if (unit->events123C.size()) {
        List<UnitEvent123C>::iterator it = unit->events123C.begin();
        while (it != unit->events123C.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent123C e = *it;
                BattleUnit_SetBloom(unit, e.a, e.b, e.c, e.d, e.cond);
                it = unit->events123C.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_SetBloom(BattleUnit *unit, int ev, int p2, int p3, int p4, int p5)
{
    int result = BattleUnit_CheckCond(unit, p5);
    if (result == 0) {
        return 0;
    }
    g_GameState.screenParams[0] = ev;
    g_GameState.screenParams[1] = p2;
    g_GameState.screenParams[2] = p3;
    g_GameState.screenParams[3] = p4;
    return 1;
}

void BattleUnit_QueueText(BattleUnit *owner, int index, const char *text, int value, int extra)
{
    if (index < 0) {
        return;
    }

    UnitTextEvent item;
    item.frame = index;
    strcpy((char *)item.text, text);
    item.value = value;
    item.cond = extra;
    owner->textEvents.push_back(item);
}

int BattleUnit_RunTextEvents(BattleUnit *owner)
{
    if (owner->textEvents.size()) {
        List<UnitTextEvent>::iterator it = owner->textEvents.begin();
        while (it != owner->textEvents.end()) {
            if ((*it).frame == owner->frame) {
                UnitTextEvent event = *it;
                BattleUnit_ShowText(owner, (int)event.text, event.value, event.cond);
                it = owner->textEvents.erase(it);
            } else {
                ++it;
            }
        }
    }
    return 0;
}

int BattleUnit_ShowText(BattleUnit *unit, int arg1, int frames, int arg3)
{
    int temp_v0;

    if (BattleUnit_CheckCond(unit, arg3) != 0) {
        temp_v0 = (int)Battle_GetHud();
        if (temp_v0 != 0) {
            BattleHud_ShowText((BattleHud *)temp_v0, arg1, frames);
        }
        return 1;
    }
    return 0;
}

void BattleUnit_QueuePropShow(BattleUnit *owner, int index, unsigned char enabled, int value, int extra)
{
    if (index < 0) {
        return;
    }

    UnitEvent1244 item;
    item.frame = index;
    item.a = enabled;
    item.b = value;
    item.cond = extra;
    owner->events1244.push_back(item);
}

int BattleUnit_RunPropShowEvents(BattleUnit *unit)
{
    if (unit->events1244.size()) {
        List<UnitEvent1244>::iterator it = unit->events1244.begin();
        while (it != unit->events1244.end()) {
            if ((*it).frame == unit->frame) {
                UnitEvent1244 e = *it;
                BattleUnit_ShowProp(unit, e.a, e.b, e.cond);
                it = unit->events1244.erase(it);
            } else
                ++it;
        }
    }
    return 0;
}

int BattleUnit_ShowProp(BattleUnit *state, unsigned char value, int group, int kind)
{
    int ready = BattleUnit_CheckCond(state, kind);
    if (ready) {
        if (group == 0) {
            state->propVisible = value;
        } else {
            BattleUnit *entries[4];
            int i = 0;
            do {
                entries[i] = 0;
                ++i;
            } while (i < 4);
            BattleUnit_GetTargets(state, group, entries);
            int j = 0;
            BattleUnit **cursor = entries;
            do {
                BattleUnit *entry = *cursor;
                if (entry) {
                    if (entry == state) {
                        state->propVisible = value;
                    } else {
                        BattleUnit_ShowProp(entry, value, 0, 0);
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
