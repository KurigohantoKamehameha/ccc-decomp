#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/motion_set.h"
#include "game/actor.h"
#include "game/action_funcs.h"
#include "game/actor_actions.h"
#include "game/actor_callback_funcs.h"
#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"
#include "game/actor_globals.h"
#include "game/actor_kinds.h"
#include "game/actor_ref_funcs.h"
#include "game/actor_textures_funcs.h"
#include "game/angle.h"
#include "game/angle_funcs.h"
#include "game/area_shape.h"
#include "game/area_shape_funcs.h"
#include "game/array_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_anim_paks_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_rotation_list_funcs.h"
#include "game/chara_sound_funcs.h"
#include "game/collision_data_funcs.h"
#include "game/collision_group_funcs.h"
#include "game/d_list_funcs.h"
#include "game/design_data_funcs.h"
#include "game/design_parts.h"
#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/event_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/field_funcs.h"
#include "game/field_scene.h"
#include "game/field_status_funcs.h"
#include "game/flag_funcs.h"
#include "game/footstep_funcs.h"
#include "game/game_camera.h"
#include "game/game_flags.h"
#include "game/libc_funcs.h"
#include "game/look_at_funcs.h"
#include "game/mat4_axes.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/pad.h"
#include "game/palette_anim_funcs.h"
#include "game/rng.h"
#include "game/save.h"
#include "game/script.h"
#include "game/script_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/types.h"
#include "game/vec.h"
#include "game/vec3_funcs.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

extern "C" {
extern REF(const char) g_AnkleShapeName[UNSIZED];
extern REF(const char) g_AnkleShapeNames[2];
extern const double g_PathTurnEpsilon;
}

void Actor_MakePartner(const char *name)
{
    Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    Actor *actor = Actor_FindByName(name);
    if (player && actor) {
        Actor *previous;
        unsigned int f;
        if (player->partner)
            player->partner->leader = 0;
        ActorMgr_Remove(actor);
        DList_InsertBefore((DListNode *)&g_ActorMgr[0].node, (DListNode *)&actor->node);
        DList_InsertBefore((DListNode *)&g_ActorMgr[0].link, (DListNode *)&actor->link);
        actor->owner = g_ActorMgr;
        actor->flags &= ~ACTOR_UNLINKED;
        previous = player->partner;
        if (previous) {
            previous->kind = actor->kind;
            previous->leader = 0;
        }
        player->partner = actor;
        actor->leader = player;
        actor->kind = ACTOR_KIND_SERVANT;
        f = actor->flags | (ACTOR_ALWAYS_ACTIVE | ACTOR_IS_PARTNER);
        actor->flags = f;
        if (f & ACTOR_OWNS_DATA) {
            if (actor->data) {
                Mem_Free(actor->data);
                actor->data = 0;
            }
            actor->flags &= ~ACTOR_OWNS_DATA;
        }
        actor->data = (char *)&g_Save + 0xEB0;
    }
}

void Actor_SpawnReappearEffect(Actor *actor)
{
    Effect *effect = EffectSystem_Create(0x22C5000, 1);
    if (effect) {
        Mat44 matrix, world;
        Model_GetWorldMatrixById(&actor->model, 0, &world);
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] -= world.m[3][0];
        matrix.m[3][1] -= world.m[3][1];
        matrix.m[3][2] -= world.m[3][2];
        Effect_SetMatrix(effect, &matrix);
        effect->updateCallback = FieldEffect_FollowActor;
        effect->updateArg = actor;
    }
}

Actor *Actor_Ctor(Actor *actor)
{
    actor->vtable = &Actor_vtable;
    actor->fade.state = 0;
    actor->fade.from.v = 0;
    actor->fade.to.v = 0;
    actor->fade.cur.v = -1;
    actor->fade.time = 0;
    actor->fade.length = 0;
    Script_Init(&actor->script);
    Script_Init(&actor->script2);
    Model_Ctor(&actor->model);
    CharaRotationList_Ctor((CharaRotationList *)actor->rotations);
    LookAt_Ctor(&actor->motion);
    ActorCallback_Ctor(&actor->materialAnimCallback);
    CharaAnimPaks_Ctor(&actor->animPaks);
    actor->effect = 0;
    ActorTextures_Ctor(&actor->eyeTextures);
    ActorTextures_Ctor(&actor->mouthTextures);
    ActorTextures_Ctor(&actor->costumeTextures);
    actor->modelVariant = 1;
    actor->variant = -1;
    __vec_new(actor->paletteAnims, 4, sizeof(PaletteAnim), PaletteAnim_Ctor);
    actor->data = 0;
    actor->skillTable = 0;
    actor->freeSkills = 0;
    actor->fx = 0;
    __vec_new(actor->effects, 8, sizeof(REF(ActorEffect)), ActorRef_Ctor);
    DList_Init((DListNode *)&actor->node);
    actor->node.actor = actor;
    DList_Init((DListNode *)&actor->link);
    actor->link.actor = actor;
    Actor_Reset(actor);
    actor->file = 0;
    actor->effect = 0;
    actor->attachment = 0;
    actor->textures = 0;
    actor->textureSet = 0;
    actor->data = 0;
    actor->charaId = -1;
    actor->skillTable = 0;
    return actor;
}

void Actor_Dtor(Actor *actor, unsigned int mode)
{
    if (actor) {
        actor->vtable = &Actor_vtable;
        if (actor->fx) {
            Effect_Delete(actor->fx);
            actor->fx = 0;
        }
        Actor_FreePartFades(actor);
        __vec_delete(actor->paletteAnims, 4, sizeof(PaletteAnim), PaletteAnim_Dtor, 0, 0);
        CharaAnimPaks_Dtor(&actor->animPaks, 2);
        ActorCallback_Dtor(&actor->materialAnimCallback, 2);
        LookAt_Dtor(&actor->motion, 2);
        CharaRotationList_Dtor((CharaRotationList *)&actor->rotations, 2);
        Model_Dtor(&actor->model, 2);
        if (&actor->script2)
            Script_Dtor(&actor->script2, 2);
        Script_Dtor(&actor->script, 2);
        if (mode & 1)
            Mem_Free(actor);
    }
}

void Actor_AttachDefaultEffect(Actor *actor, int id, int variant)
{
    if (id == 0x98 && variant == 3)
        actor->fx = FieldEffect_Attach(actor, 0x2032320, 0xD, 4, -1.0f);
}

void Actor_ClearRotationList(Actor *actor)
{
    actor->model.rotations = 0;
    CharaRotationList_Clear((CharaRotationList *)&actor->rotations);
}

inline void UpdateMovementAdd(Vec3WA &p, const Vec3W &b)
{
    Vec3WA t;
    Vec3WA r;
    Vfpu_Vec3Add(&r, &p, &b);
    t.x = r.x;
    t.y = r.y;
    t.z = r.z;
    p = t;
}

void Actor_UpdateMovement(Actor *actor)
{
    Vec3WA head;
    ActorMotion *lookAt = &actor->motion;
    if (actor->moveFlags & ACTOR_MOVE_POSITION) {
        Vec3WA p;
        Actor_GetPos(actor, &p);
        UpdateMovementAdd(p, (*(Vec3W *)&actor->velocity));
        Actor_SetPosVec(actor, &p);
    }
    if (actor->moveFlags & ACTOR_MOVE_TURN) {
        Vec3WA r;
        r.x = 0;
        r.y = Actor_GetYaw(actor) + actor->turnSpeed;
        r.z = 0;
        Actor_SetRotationVec(actor, &r);
    }
    if (actor->moving) {
        actor->moveTime += -1.0f;
        if (actor->moveTime <= 0) {
            if (actor->moveFlags & ACTOR_MOVE_TURN) {
                actor->moveFlags &= ~ACTOR_MOVE_TURN;
                actor->turnSpeed = 0;
                Vec3WA r;
                r.x = 0;
                r.y = actor->turnYaw;
                r.z = 0;
                Actor_SetRotationVec(actor, &r);
            }
            if (actor->moveFlags & ACTOR_MOVE_POSITION) {
                actor->moveFlags &= ~ACTOR_MOVE_POSITION;
                Actor_SetPosVec(actor, &actor->goal);
            }
            actor->moving = 0;
        }
    }
    float height = 3.0f;
    AreaShape *area = AreaShape_FindByActor(actor);
    if (area && area->shape)
        height = area->shape->height;
    if (((actor->options & 1) && (actor->options & ~1) == 0) || actor->motion.ignoreRange == 1)
        LookAt_Unhold(lookAt);
    else {
        LookAt_Hold(lookAt);
        LookAt_SyncToPose(lookAt);
    }
    if (actor->moveFlags & ACTOR_MOVE_TURN)
        LookAt_SetTurning(lookAt);
    else
        LookAt_ClearTurning(lookAt);
    Actor_GetHeadPos(actor, &head);
    LookAt_Update(lookAt, &head, &actor->rot, height);
    Effect *effect = actor->fx;
    if (effect)
        effect->color.w = actor->model.alpha / 255.0f;
}

void Actor_Update(Actor *actor)
{
    int i;
    PaletteAnim *entry;
    Vec4 *pos;
    Vec4 *angle;
    Actor_UpdateMovement(actor);
    Actor_UpdateFade(actor);
    Actor_UpdateFace(actor);
    Actor_UpdateTint(actor);
    i = 0;
    entry = actor->paletteAnims;
    pos = (Vec4 *)&actor->position;
    do {
        PaletteAnim_Update(entry);
        ++i;
        ++entry;
    } while (i < 4);
    angle = (Vec4 *)&actor->rot;
    actor->model.rotation.x = angle->x;
    actor->model.rotation.y = angle->y;
    actor->model.rotation.z = angle->z;
    if (pos) {
        actor->model.position.x = pos->x;
        actor->model.position.y = pos->y;
        actor->model.position.z = pos->z;
    }
    Model_Update(&actor->model);
}

static inline void ApplyPaletteAnims(Actor *actor)
{
    int i;
    for (i = 0; i < 4; i++)
        PaletteAnim_Apply(&actor->paletteAnims[i]);
}

static inline void RestorePaletteAnims(Actor *actor)
{
    int i;
    for (i = 0; i < 4; i++)
        PaletteAnim_Restore(&actor->paletteAnims[i]);
}

void Actor_Draw(Actor *actor)
{
    ApplyPaletteAnims(actor);
    Model_DrawSorted(&actor->model);
    RestorePaletteAnims(actor);
}

void Actor_SetPosVec(Actor *actor, const AnyVec3 *position)
{
    const Vec3 *point = (const Vec3 *)position;
    Actor_SetPos(actor, point->x, point->y, point->z);
}

void Actor_SetPos(Actor *actor, float x, float y, float z)
{
    Vec3WA *position;
    actor->pos.x = x;
    actor->pos.y = y;
    actor->pos.z = z;
    actor->position.x = x;
    actor->position.y = y;
    actor->position.z = z;
    position = &actor->position;
    if (position) {
        actor->model.position.x = position->x;
        actor->model.position.y = position->y;
        actor->model.position.z = position->z;
    }
    Actor_UpdateWorldMatrix(actor);
}

float Actor_GetYaw(Actor *actor)
{
    if (actor->rot.x == 0.0f && actor->rot.z == 0.0f)
        actor->rot.y = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
    return actor->rot.y;
}

void Actor_SetRotationVec(Actor *actor, const AnyVec3 *rotation)
{
    const Vec3 *vector = (const Vec3 *)rotation;
    Vec3 *result;
    actor->rot.x = vector->x;
    actor->rot.y = vector->y;
    actor->rot.z = vector->z;
    result = ((Vec3 *)&actor->rot);
    actor->model.rotation.x = result->x;
    actor->model.rotation.y = result->y;
    actor->model.rotation.z = result->z;
    Actor_SetRotY(actor, vector->y);
}

void Actor_SetRotation(Actor *actor, const AnyVec3 *rotation)
{
    const Vec4 *angle = (const Vec4 *)rotation;
    Vec4 pos;
    Mat44 matrix;
    actor->rot.x = angle->x;
    actor->rot.y = angle->y;
    actor->rot.z = angle->z;
    Vec4 *current = ((Vec4 *)&actor->rot);
    actor->model.rotation.x = current->x;
    actor->model.rotation.y = current->y;
    actor->model.rotation.z = current->z;
    pos.x = actor->pos.x;
    pos.y = actor->pos.y;
    pos.z = actor->pos.z;
    pos.w = 1.0f;
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotX(&matrix, &matrix, actor->rot.x);
    sceVfpuMatrix4RotY(&matrix, &matrix, actor->rot.y);
    sceVfpuMatrix4RotZ(&matrix, &matrix, actor->rot.z);
    Vfpu_Mat4Translate(&matrix, &matrix, &pos);
    memcpy(&actor->right, &matrix, sizeof(matrix));
    Actor_UpdateWorldMatrix(actor);
}

struct FMat {
    Vec4 x, y, z, w;

    FMat() {}

    FMat(const Vec4 &a, const Vec4 &b, const Vec4 &c, const Vec4 &d) : x(a), y(b), z(c), w(d) {}
};

void Actor_UpdateWorldMatrix(Actor *actor)
{
    FMat worldMatrix;
    *(Mat4 *)&worldMatrix = Actor_GetWorldMatrix(actor);
    FMat b(worldMatrix.x, worldMatrix.y, worldMatrix.z, worldMatrix.w);
    actor->model.matrix = *(Mat4 *)&b;
}

void Actor_SetScale(Actor *actor, float scale)
{
    actor->scale.x = scale;
    Model_SetScale(&actor->model, scale);
}

void Actor_SetSpeedFixed(Actor *actor, int speed)
{
    actor->model.speed = (float)((((float)speed) * 0.00390625f) * 2.0f);
    actor->script.speed = speed;
}

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v >= lo ? (hi < v ? hi : v) : lo;
}

void Actor_SetSpeed(Actor *actor, float v)
{
    float r = Clamp<float>(v, 0.0f, 10.0f);
    actor->script.speed = (int)r;
    actor->model.speed = r * 2.0f;
}

Vec3WA *Actor_BackupPos(Actor *actor)
{
    actor->position.x = actor->pos.x;
    actor->position.y = actor->pos.y;
    actor->position.z = actor->pos.z;
    return &actor->position;
}

extern "C" AnyVec3 *Actor_GetPos(Actor *actor, AnyVec3 *out)
{
    ((Vec3 *)out)->x = actor->pos.x;
    ((Vec3 *)out)->y = actor->pos.y;
    ((Vec3 *)out)->z = actor->pos.z;
    return out;
}

void Actor_SetRotY(Actor *actor, float y)
{
    Vec4 pos;
    Mat44 matrix;
    actor->rot.y = y;
    pos.x = actor->pos.x;
    pos.y = actor->pos.y;
    pos.z = actor->pos.z;
    pos.w = 1.0f;
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotX(&matrix, &matrix, actor->rot.x);
    sceVfpuMatrix4RotY(&matrix, &matrix, actor->rot.y);
    sceVfpuMatrix4RotZ(&matrix, &matrix, actor->rot.z);
    Vfpu_Mat4Translate(&matrix, &matrix, &pos);
    memcpy(&actor->right, &matrix, sizeof(matrix));
    Actor_UpdateWorldMatrix(actor);
}

AnyVec3 *Actor_GetRotation(Actor *actor)
{
    if (actor->rot.x == 0.0f && actor->rot.z == 0.0f)
        actor->rot.y = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
    return &actor->rot;
}

int Actor_GetBoneMatrix(Actor *actor, int id, void *dst)
{
    char buf[0x40];
    Model_GetWorldMatrixById((Model *)&actor->model.flags, id, buf);
    memcpy(dst, buf, 0x40);
    return 1;
}

inline void MoveToCopy(Vec3WA &o, const Vec3WA &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void MoveToSub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3WA r;
    Vfpu_Vec3Sub(&r, &a, &b);
    MoveToCopy(o, r);
}

inline void MoveToNormalize(Vec3WA &o, const Vec3WA &a)
{
    Vec3WA r;
    Vfpu_Vec3Normalize(&r, &a);
    MoveToCopy(o, r);
}

inline Vec3WA operator*(const Vec3WA &a, float k)
{
    Vec3WA r;
    Vfpu_Vec3Scale(&r, &a, k);
    return r;
}

inline void MoveToScale(Vec3WA &o, const Vec3WA &a, float k)
{
    const Vec3WA *position = &a;
    Vec3WA r;
    Vfpu_Vec3Scale(&r, position, k);
    MoveToCopy(o, r);
}

inline float MoveToLength(const Vec3WA &v)
{
    return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

void Actor_MoveTo(Actor *actor, const AnyVec3 *target, float speed)
{
    Vec3WA t, dir, delta, pos;
    Actor_GetPos(actor, &pos);
    MoveToSub(t, *(const Vec3WA *)target, pos);
    delta = t;
    MoveToNormalize(dir, delta);
    MoveToScale(t, dir, speed);
    actor->velocity = t;
    actor->moveTime = MoveToLength(delta) / speed;
    actor->goal = *(const Vec3WA *)target;
    actor->moving = 1;
    actor->moveFlags |= ACTOR_MOVE_POSITION;
    actor->flags |= 0x10;
}

int Actor_TurnTowardPosition(Actor *actor, const AnyVec3 *target, float speed)
{
    Vec3A delta;
    Vec3A facing;
    Vec3A position;
    float yaw = Actor_GetYaw(actor);
    Actor_GetPos(actor, &position);
    Sub(delta, *(const Vec3A *)target, position);
    facing = delta;
    float direction = sceVfpuScalarAtan2(facing.x, facing.z);
    float angle = Angle_AbsDiffRad(direction, yaw);
    speed *= DEG_TO_RAD;
    actor->turnSpeed = speed;
    actor->moveTime = fabs(angle) / speed;
    if (angle < 0.0f)
        actor->turnSpeed = -speed;
    actor->turnYaw = angle + yaw;
    actor->moving = 1;
    unsigned motion = actor->moveFlags;
    actor->moveFlags = motion | ACTOR_MOVE_TURN;
    unsigned flags = actor->flags;
    actor->flags = flags | 0x10;
    if (fabs(angle) >= 0.2617994f)
        return 1;
    return 0;
}

int Actor_TurnToRad(Actor *actor, float direction, float speed)
{
    float yaw = Actor_GetYaw(actor);
    float angle = Angle_AbsDiffRad(direction, yaw);
    speed *= DEG_TO_RAD;
    actor->turnSpeed = speed;
    actor->moveTime = fabs(angle) / speed;
    if (angle < 0.0f)
        actor->turnSpeed = -speed;
    actor->turnYaw = angle + yaw;
    actor->moving = 1;
    unsigned motion = actor->moveFlags;
    actor->moveFlags = motion | ACTOR_MOVE_TURN;
    unsigned flags = actor->flags;
    actor->flags = flags | 0x10;
    if (fabs(angle) >= 0.2617994f)
        return 1;
    return 0;
}

int Actor_TurnToDeg(Actor *actor, float direction, float speed)
{
    float yaw = Actor_GetYaw(actor);
    direction *= DEG_TO_RAD;
    float angle = Angle_AbsDiffRad(direction, yaw);
    speed *= DEG_TO_RAD;
    actor->turnSpeed = speed;
    actor->moveTime = fabs(angle) / speed;
    if (angle < 0.0f)
        actor->turnSpeed = -speed;
    actor->turnYaw = direction;
    actor->moving = 1;
    unsigned motion = actor->moveFlags;
    actor->moveFlags = motion | ACTOR_MOVE_TURN;
    unsigned flags = actor->flags;
    actor->flags = flags | 0x10;
    if (fabs(angle) >= 0.2617994f)
        return 1;
    return 0;
}

void Actor_HaltMove(Actor *actor)
{
    actor->moving = 0;
    actor->moveTime = 0.0f;
    actor->moveFlags = (actor->moveFlags & ~(ACTOR_MOVE_POSITION | ACTOR_MOVE_TURN));
}

int Actor_IsMoveDone(Actor *actor)
{
    if (actor->moving != 0) {
        return 0;
    }
    return 1;
}

void Actor_PlayFootstep(Actor *actor, int stepped)
{
    if (!(unsigned char)stepped)
        return;
    if (actor->stateFlags & ACTOR_STATE_SILENT_STEPS)
        return;
    if (actor->id == CHARA_GILGAMESH && !actor->variant) {
        int sound = 49;
        if (actor->stateFlags & ACTOR_STATE_SECOND_FOOT_RAISED)
            sound = 50;
        Sound_PlaySeAtPos((Addr)g_Sound, sound, &actor->position, 5.0f, 24.0f, 1.0f, 0.5f);
    } else {
        if ((g_GameState.flags & GAME_DUNGEON) && Chara_GetKind(actor) == 2)
            return;
        Footstep_PlaySe(
            (void *)AS_POINTER(actor->flags), 0, actor->groundAttr, (const Vec3WA *)((Vec3 *)&actor->position));
    }
}

void Actor_Reappear(Actor *actor)
{
    actor->secondLock = 90;
    Actor_StartFade(actor, 1, -1, 4);
    actor->stateFlags &= ~ACTOR_STATE_INVISIBLE;
    Actor_SpawnReappearEffect(actor);
    if (actor->partner && (actor->partner->stateFlags & (ACTOR_STATE_INVISIBLE | ACTOR_STATE_UNTARGETABLE))) {
        // Original bug: the player is shown again here, not the partner.
        Actor_StartFade(actor, 1, -1, 4);
        actor->stateFlags &= ~ACTOR_STATE_INVISIBLE;
        Actor_SpawnReappearEffect(actor->partner);
    }
}

int Actor_ApplyHpMpEffect(Actor *actor, int kind, int amount, int parameter)
{
    int change = 0;
    switch (kind) {
    case 0:
    case 1:
        if (CharaId_Kind(actor->charaId) == 0) {
            int current = Chara_GetMp(actor);
            int maximum = Chara_GetMaxMp(actor);
            change = Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum);
            Chara_AddMp(actor, change);
        } else {
            int current = Chara_GetHp(actor);
            int maximum = Chara_GetMaxHp(actor);
            change = Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum);
            Chara_AddHp(actor, change);
        }
        break;
    case 13:
    case 29:
        if (CharaId_Kind(actor->charaId) == 0) {
            int current = Chara_GetMp(actor);
            int maximum = Chara_GetMaxMp(actor);
            change = (int)(0u - Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum));
            Chara_AddMp(actor, change);
        } else {
            int current = Chara_GetHp(actor);
            int maximum = Chara_GetMaxHp(actor);
            change = (int)(0u - Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum));
            Chara_AddHp(actor, change);
        }
        break;
    case 2:
    case 3: {
        int current = Chara_GetMp(actor);
        int maximum = Chara_GetMaxMp(actor);
        change = Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum);
        Chara_AddMp(actor, change);
    } break;
    case 4:
    case 5:
        if (CharaId_Kind(actor->charaId) != 0) {
            int current = Chara_GetHp(actor);
            int maximum = Chara_GetMaxHp(actor);
            change = Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum);
            Chara_AddHp(actor, change);
        }
        {
            int current = Chara_GetMp(actor);
            int maximum = Chara_GetMaxMp(actor);
            change = Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum);
            Chara_AddMp(actor, change);
        }
        break;
    }
    return change;
}

void Actor_UpdateAnimPaks(Actor *actor)
{
    CharaAnimPaks_UpdateStub(&actor->animPaks);
}

int Actor_SelectAnkle(Actor *actor, int selection)
{
    int kind = actor->id;
    REF(const char) * names;
    int count;
    if (kind >= 0 && kind < 2) {
        names = g_AnkleShapeName;
        count = 1;
    } else {
        names = g_AnkleShapeNames;
        count = 2;
    }
    if (!names || count < 0 || selection >= count)
        return 0;
    int i = 0;
    if (i < count) {
        REF(const char) *cursor = names;
        do {
            Model_ShowMesh(&actor->model, names[i], 0);
            ++i;
            ++cursor;
        } while (i < count);
    }
    int shown = 1;
    Model_ShowMesh(&actor->model, names[selection], 1);
    return shown;
}

int Actor_HasHitId(Actor *actor, int v)
{
    for (int i = 0; i < 16; i++)
        if (actor->hitIds[i] == v)
            return 1;
    return 0;
}

void Actor_AddHitId(Actor *actor, int v)
{
    actor->hitIds[actor->hitIdCount] = v;
    actor->hitIdCount++;
    if (actor->hitIdCount == 16)
        actor->hitIdCount = 0;
}

void Actor_FollowFieldPath(Actor *self, const char *name, float speed, int flags)
{
    int id = Field_FindPoint((Addr)name);
    int scratch;

    if (id != -1) {
        Vec3 *position = (Vec3 *)Field_GetPoint(id, (Addr)&scratch);
        Actor_SetPos(self, position->x, position->y, position->z);

        self->followPath = id;
        self->followIndex = 0;
        self->followSpeed = speed;
        self->followFlags |= ACTOR_FOLLOW_ACTIVE;
        self->followFlags &= ~ACTOR_FOLLOW_DONE;
        self->followFlags |= flags;
    }
}

void Actor_ClearFollow(Actor *actor)
{
    actor->followFlags = 0;
}

int Actor_IsFollowDone(Actor *actor)
{
    if (!((actor->followFlags & ACTOR_FOLLOW_ACTIVE) != 0)) {
        return 1;
    }
    return (actor->followFlags & ACTOR_FOLLOW_DONE);
}

void Actor_SetDrawDistance(Actor *actor, float drawDistance)
{
    actor->drawDistance = drawDistance;
}

int Actor_GetVariant(Actor *actor)
{
    return actor->variant;
}

int Actor_GetModelVariant(Actor *actor)
{
    return actor->modelVariant;
}

void Actor_DeleteEffect(Actor *actor)
{
    if (actor->fx == 0) {
        return;
    }
    FieldEffect_Delete((Addr)actor->fx);
    actor->fx = 0;
}

inline bool Ready(ActorEffect *actorEffect)
{
    return actorEffect->data && actorEffect->list && actorEffect->pack;
}

void Actor_DeleteStepEffects(Actor *actor)
{
    for (int i = 0; i < 8; i++) {
        if (actor->effects[i]) {
            if (Ready(actor->effects[i]))
                Effect_Delete((Effect *)actor->effects[i]);
            actor->effects[i] = 0;
        }
    }
}

struct EffectRef {
    REF(ActorEffect) effect;

    EffectRef() : effect(0) {}
};

static inline bool IsAlive(ActorEffect *effect)
{
    return effect->data && effect->list && effect->pack;
}

void Actor_PruneStepEffects(Actor *actor)
{
    for (int i = 0; i < 8; i++) {
        if (actor->effects[i] && !IsAlive(actor->effects[i]))
            (EffectRef &)actor->effects[i] = EffectRef();
    }
}

inline bool Live7(ActorEffect *actorEffect)
{
    if (!actorEffect)
        return false;
    return actorEffect->data && actorEffect->list && actorEffect->pack;
}

inline float Time5(ActorEffect *actorEffect)
{
    float f = 0.0f;
    ActorEffect *effect = actorEffect;
    bool r = effect->data && effect->list && effect->pack;
    if (r)
        f = Effect_GetMaxLife((Effect *)actorEffect);
    return f;
}

void Actor_SpawnStepEffect(Actor *actor, Mat4Axes *mat)
{
    int id = Footstep_GetEffectId();
    int area = -1;
    int *bg = (int *)BgField_Get();
    if (bg)
        area = *bg;
    if (area != -1 && id != -1) {
        int n = area != 0x3C ? 4 : 8;
        float best = 9999.0f;
        bool done = false;
        int pick = -1;
        for (int i = 0; i < n; i++) {
            ActorEffect *actorEffect = actor->effects[i];
            if (!actorEffect) {
                done = true;
                actorEffect = actor->effects[i] = (ActorEffect *)EffectSystem_Create(id, 1);
                if (actorEffect)
                    Effect_SetMatrix((Effect *)actorEffect, mat);
                break;
            }
            float age = Time5(actorEffect);
            if (age <= best) {
                best = age;
                pick = i;
            }
        }
        if (!done) {
            if (Live7(actor->effects[pick]))
                Effect_Delete((Effect *)actor->effects[pick]);
            ActorEffect *actorEffect = actor->effects[pick] = (ActorEffect *)EffectSystem_Create(id, 1);
            if (actorEffect)
                Effect_SetMatrix((Effect *)actorEffect, mat);
        }
    }
}

inline void Set(Vec3WA &v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

void Actor_Reset(Actor *actor)
{
    Set(actor->position, 0, 0, 0);
    actor->prevPosition = actor->position;
    Set(actor->rot, 0, 0, 0);
    actor->prevRot = actor->rot;
    actor->scale.x = 1.0f;
    Set(actor->velocity, 0, 0, 0);
    actor->moveFlags = 0;
    actor->moving = 0;
    actor->aiGoal = 0;
    actor->aiPos.x = 0;
    actor->aiPos.y = 0;
    actor->aiPos.z = 0;
    actor->action = ACTION_IDLE;
    actor->currentAction = ACTION_NONE;
    actor->primaryAction = ACTION_NONE;
    actor->assetFlags = 0;
    actor->options = 1;
    actor->stateFlags = 0;
    actor->reactions = 0;
    actor->actionFlags = 0;
    actor->aiEvents = 0;
    actor->frameCounter = 18000;
    actor->speed = 0;
    actor->acceleration = 0;
    actor->f54 = 0;
    actor->f5C = 0;
    actor->hidden = 0;
    actor->nextHidden = 0;
    actor->groundAttr = 0;
    actor->onGround = 0;
    actor->serial = -1;
    memset(actor->hitIds, -1, 0x40);
    actor->hitIdCount = 0;
    actor->f80 = 0;
    actor->fadeStep = 0;
    actor->f6C = 0;
    actor->blinkTime = 0;
    actor->safeTime = 0;
    actor->footprintDelay = 0;
    actor->motionMode = 1;
    actor->usedItemCategory = -1;
    actor->usedItemId = -1;
    actor->usedSkill = -1;
    actor->skillCost = 0;
    actor->timer = 0;
    actor->targetActor = 0;
    memset(&actor->autoWinCount, 0, 0x10);
    actor->pendingTrigger = -1;
    actor->firstLock = 0;
    actor->secondLock = 0;
    actor->reappearDelay = 0;
    actor->lookPose = 0;
    actor->partFades = 0;
    actor->partFadeCount = 0;
    actor->glassColorId = 0;
    actor->legColorId = 0;
    actor->hiShapeShown = 0;
    actor->tintMode = 0;
    actor->f1BA4 = 0;
    actor->battleEnemyId = -1;
    actor->scriptMarker = -1;
    actor->scriptEntry = -1;
    actor->overlayState = 0;
    memset(&actor->followFlags, 0, 0x10);
    actor->drawDistance = 16.0f;
    actor->speedScale = 1.0f;
    actor->baseSpeedScale = 1.0f;
    actor->cooldown = 0;
    actor->scriptMotion = -1;
    Actor_DeleteStepEffects(actor);
}

inline float GetMotionLength(void *motion)
{
    return Motion_GetLength((Motion *)motion);
}

inline float GetTimeLeft(const Actor *actor)
{
    if (!actor->model.motion)
        return 0.0f;
    if (!(actor->model.frame < GetMotionLength(actor->model.motion)))
        return 0.0f;
    return GetMotionLength(actor->model.motion) - actor->model.frame;
}

void Actor_UpdateFootsteps(Actor *actor, int air)
{
    int inAir = air;
    Vec4A position;
    Mat4Axes matrix;
    bool step = false;
    Actor_PruneStepEffects(actor);
    if (ACTOR_STATE_INVISIBLE & actor->stateFlags)
        return;
    float limit, height;
    float value;
    Addr bgField = BgField_Get();
    if (bgField && BgField_IsHidden((BgField *)bgField))
        return;
    Actor_GetPos(actor, &position);
    if (Flag_Get(0x60)) {
        if (actor->motionSet && (actor->action == ACTION_WALK || actor->action == ACTION_RUN) &&
            (actor->motionSet->flags & MOTION_SET_DONE))
            step = true;
    } else {
        if (actor->id == 0x9B) {
            if (actor->motionSet && actor->scriptMotion == 3 && GetTimeLeft(actor) == 0.0f)
                step = true;
        } else if (actor->id == CHARA_MELTLILITH) {
            if (actor->motionSet && actor->scriptMotion == 0x13A && GetTimeLeft(actor) == 0.0f)
                step = true;
        }
        if (!step) {
            Model_GetWorldMatrixById(&actor->model, 0x10, &matrix);
            int leftRaised = actor->stateFlags & ACTOR_STATE_FIRST_FOOT_RAISED;
            height = __builtin_allegrex_abs_s(position.y - matrix.pos.y + actor->footRestHeight);
            if (!leftRaised) {
                limit = 0.05f;
                float next = height;
                if (Flag_Get(0x62))
                    limit = 0.025f;
                else if (Flag_Get(0x7E))
                    limit = (actor->id == 0) ? 0.003f : 0.0125f;
                if (next > limit)
                    actor->stateFlags |= ACTOR_STATE_FIRST_FOOT_RAISED;
            } else {
                float temp = height;
                limit = 0.025f;
                if (Flag_Get(0x62))
                    limit = 0.0125f;
                else if (Flag_Get(0x7E))
                    limit = (actor->id == 0) ? 0.003f : 0.005f;
                if (limit > temp) {
                    actor->stateFlags &= ~ACTOR_STATE_FIRST_FOOT_RAISED;
                    step = true;
                }
            }
            Model_GetWorldMatrixById(&actor->model, 0x13, &matrix);
            height = __builtin_allegrex_abs_s(position.y - matrix.pos.y + actor->footRestHeight);
            if (!(ACTOR_STATE_SECOND_FOOT_RAISED & actor->stateFlags)) {
                limit = 0.05f;
                if (Flag_Get(0x62))
                    limit = 0.025f;
                else if (Flag_Get(0x7E))
                    limit = (!actor->id ? 0.006f : 0.0125f);
                value = height;
                if (value > limit)
                    actor->stateFlags |= ACTOR_STATE_SECOND_FOOT_RAISED;
            } else {
                limit = 0.025f;
                if (Flag_Get(0x62))
                    limit = 0.0125f;
                else if (Flag_Get(0x7E))
                    limit = (actor->id == 0) ? 0.003f : 0.005f;
                float local = height;
                if (limit > local) {
                    actor->stateFlags &= ~ACTOR_STATE_SECOND_FOOT_RAISED;
                    step = true;
                }
            }
        }
        Actor_SpawnFootprints(actor, inAir, step);
    }
    Actor_PlayFootstep(actor, step);
}

inline float Abs(float v)
{
    return __builtin_allegrex_abs_s(v);
}

inline bool LeavesFootprints(GameState *gameState)
{
    return gameState->area != 0x9C && gameState->area != 0x9D;
}

void Actor_SpawnFootprints(Actor *actor, int air, unsigned char step)
{
    bool allowed = true, blocked = false, visible = true;
    Vec3A pos;
    Mat4Axes bone;
    Vec4A base;
    Mat4Axes matrix, turn;
    Vec3A normal;
    if (!step)
        return;
    if (actor->stateFlags & ACTOR_STATE_INVISIBLE)
        return;
    void *bg = (void *)BgField_Get();
    if (bg && BgField_IsHidden((BgField *)bg))
        return;
    if ((g_GameState.flags & GAME_DUNGEON) && Chara_GetKind(actor) == 2)
        return;
    if (!Event_IsActive() && actor->kind >= ACTOR_KIND_OTHER)
        visible = false;
    Actor_GetPos(actor, &pos);
    if (Field_HasFlag(FIELD_SHADOWS_ON_TOP))
        allowed = false;
    if (!BgField_CheckCurrentWalkable(&pos))
        blocked = LeavesFootprints(&g_GameState);
    for (int i = 0; i < 2; i++) {
        if (!step)
            continue;
        switch (i) {
        case 0:
            Model_GetWorldMatrixById(&actor->model, 0x10, &bone);
            break;
        case 1:
            Model_GetWorldMatrixById(&actor->model, 0x13, &bone);
            break;
        }
        // The match depends on the name "offset"
        float limit, offset;
        offset = pos.y - bone.pos.y + actor->footRestHeight;
        limit = 0.025f;
        offset = Abs(offset);
        if (Flag_Get(0x62))
            limit = 0.0125f;
        else if (Flag_Get(0x7E)) {
            if (i == 0) {
                if (actor->id == 0)
                    limit = 0.0015f;
                else
                    limit = 0.005f;
            } else {
                if (actor->id == 0)
                    limit = 0.003f;
                else
                    limit = 0.005f;
            }
        }
        if (limit <= offset)
            continue;
        if (visible && !actor->footprintDelay && (g_GameState.flags & GAME_DUNGEON) && allowed) {
            if (air || (actor->onGround && !blocked)) {
                Vfpu_Mat4Identity(&matrix);
                if (actor->onGround) {
                    int aligned = 1;
                    int id = Footstep_GetEffectId();
                    if (id == 0x2002050 || id == 0x200206E)
                        aligned = 0;
                    if (!air) {
                        normal.x = actor->groundNormal.x;
                        normal.y = actor->groundNormal.y;
                        normal.z = actor->groundNormal.z;
                        if (!aligned && (normal.y >= 0.9995f && normal.y <= 1.0005f))
                            normal.x = normal.z = 0.0f;
                        float yaw = sceVfpuScalarAtan2(normal.x, normal.z);
                        sceVfpuMatrix4RotX(&matrix, &matrix, Vec3_GetPitch((Vec3 *)&normal) + 1.5707964f);
                        sceVfpuMatrix4RotY(&matrix, &matrix, yaw);
                    }
                    base.x = bone.pos.x;
                    base.y = bone.pos.y;
                    base.z = bone.pos.z;
                    base.w = 1.0f;
                    Vfpu_Mat4Translate(&matrix, &matrix, &base);
                    matrix.pos.y = actor->position.y + 0.01f;
                    if (!air && aligned) {
                        Vfpu_Mat4Identity(&turn);
                        sceVfpuMatrix4RotY(&turn, &turn, Actor_GetYaw(actor));
                        Vfpu_Mat4Mul(&matrix, &matrix, &turn);
                    }
                } else {
                    matrix.pos.x = actor->position.x;
                    matrix.pos.y = actor->position.y;
                    matrix.pos.z = actor->position.z;
                }
                if (!(actor->assetFlags & ACTOR_ASSET_NO_FOOTPRINTS))
                    Actor_SpawnStepEffect(actor, &matrix);
            }
        }
    }
}

void Actor_UpdatePathFollow(Actor *actor)
{
    Pos3W start, end, dir, offset;
    int count;
    Pos3W t, move, t2;
    Pos3W *pt = &t, *pt2 = &t2;
    if (!(actor->followFlags & ACTOR_FOLLOW_ACTIVE) || (actor->followFlags & ACTOR_FOLLOW_DONE))
        return;
    const Vec3 *points = (const Vec3 *)Field_GetPoint(actor->followPath, (Addr)&count);
    if (!points)
        return;
    const Vec3 *segment = &actor->followIndex[points];
    start.x = segment[0].x;
    start.y = segment[0].y;
    start.z = segment[0].z;
    end.x = segment[1].x;
    end.y = segment[1].y;
    end.z = segment[1].z;
    Sub(t, end, start);
    dir = t;
    float segmentLength = Length(dir);
    Normalize(t, dir);
    dir = t;
    Sub(t, *(Pos3W *)&actor->position, start);
    offset = t;
    float dist = Length(offset);
    float step;
    if (dist + actor->followSpeed > segmentLength) {
        actor->followIndex++;
        if (actor->followIndex == count - 1) {
            if (actor->followFlags & ACTOR_FOLLOW_LOOPS) {
                actor->followIndex = 0;
                start.x = actor->followIndex[points].x;
                start.y = actor->followIndex[points].y;
                start.z = actor->followIndex[points].z;
                end.x = points[actor->followIndex + 1].x;
                end.y = points[actor->followIndex + 1].y;
                end.z = points[actor->followIndex + 1].z;
            } else {
                actor->followFlags &= ~ACTOR_FOLLOW_ACTIVE;
                actor->followFlags |= ACTOR_FOLLOW_DONE;
                Actor_SetPos(actor, end.x, end.y, end.z);
                return;
            }
        } else {
            start = end;
            end.x = points[actor->followIndex + 1].x;
            end.y = points[actor->followIndex + 1].y;
            end.z = points[actor->followIndex + 1].z;
        }
        Actor_SetPos(actor, start.x, start.y, start.z);
        step = dist + actor->followSpeed - segmentLength;
        Sub(t2, end, start);
        dir = t2;
        Normalize(t2, dir);
        dir = t2;
    } else
        step = actor->followSpeed;
    Scale(move, dir, step);
    Add(t, *(Pos3W *)&actor->position, move);
    start = t;
    Actor_SetPos(actor, start.x, start.y, start.z);
    if (actor->followFlags & ACTOR_FOLLOW_TURNS) {
        float want = sceVfpuScalarAtan2(dir.x, dir.z);
        float yaw = Actor_GetYaw(actor);
        float diff = Angle_AbsDiffRad(want, yaw);
        if (fabs(diff) > g_PathTurnEpsilon) {
            if (diff < 0.0f)
                yaw -= 0.08726646f;
            else
                yaw += 0.08726646f;
        } else
            yaw = diff + yaw;
        Actor_SetRotY(actor, yaw);
    }
}

int Actor_GetCollisionNode(Actor *actor)
{
    if (Chara_GetKind(actor) != 2)
        return 2;
    return 900;
}

void Actor_SetAction(Actor *actor, int action, int spendMp)
{
    actor->primaryAction = action;
    actor->flags |= ACTOR_HAS_PRIMARY_ACTION;
    actor->flags &= ~(0x80000 | ACTOR_PLAYING_FIXED_MOTION);
    actor->motionSet->flags &= ~MOTION_SET_LOOP;
    if (spendMp && (actor->options & 0x480) && Chara_GetMp(actor) <= 0)
        Chara_SetMp(actor, 1);
}

void Actor_SetNoCollideByName(const char *name, int enabled)
{
    ActorLink *node = 0;
    Actor *actor = 0;
    int i = 0;
    do {
        ActorLink *head = &g_ActorMgr[i].node;
        node = head->next;
        while (node != head) {
            actor = node->actor;
            if (actor && strlen(actor->name) && !strcmp(actor->name, name)) {
                if (enabled)
                    actor->stateFlags |= ACTOR_STATE_DISABLED;
                else
                    actor->stateFlags &= ~ACTOR_STATE_DISABLED;
            }
            node = node->next;
        }
        ++i;
    } while (i <= 3);
}

void Actor_UpdateBusyState(Actor *actor)
{
    actor->stateFlags &= ~(ACTOR_STATE_FREE | ACTOR_STATE_BUSY);
    if (actor->options & 0xDD0)
        actor->stateFlags |= ACTOR_STATE_BUSY;
    else
        actor->stateFlags |= ACTOR_STATE_FREE;
}

void Actor_PlayActionSe(Actor *actor, int type)
{
    int cue = -1;
    switch (type) {
    case 0: {
        Rng random;
        int roll = random.Next() % 100;
        if (roll < 33) {
            cue = 16;
        } else if (roll < 66) {
            cue = 17;
        } else {
            cue = 18;
        }
        break;
    }
    case 1:
        cue = 19;
        break;
    case 2: {
        Rng random;
        int roll = random.Next() % 100;
        if (roll < 33) {
            cue = 13;
        } else if (roll < 66) {
            cue = 14;
        } else {
            cue = 15;
        }
        break;
    }
    }
    if (cue != -1) {
        CharaSound_PlaySe(actor->id, cue, 0, 0x7F, 0x40);
    }
}

void Actor_SetMotionBlend(Actor *actor, float blend)
{
    actor->model.blendStep = blend;
    actor->stateFlags = (actor->stateFlags | ACTOR_STATE_CUSTOM_BLEND);
}

void Actor_ApplyFieldEffect(Action *action)
{
    Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    Actor *partner = Actor_FindByKind(ACTOR_KIND_SERVANT);
    REF(Actor) targets[2];
    int targetKind, target, i;
    targets[0] = targets[1] = 0;
    Action_GetTargets(action->source, &targetKind, &target);
    switch (target) {
    case 0:
        targets[0] = player;
        break;
    case 1:
        targets[0] = partner;
        break;
    case 2:
        targets[0] = player;
        targets[1] = partner;
        break;
    }
    for (i = 0; i < 2; i++) {
        if (targets[i]) {
            int mode = -1;
            Action_Apply(player, targets[i], action, &mode);
            targets[i]->fieldEffectId = action->hp;
            targets[i]->fieldEffectGroup = action->mp;
        }
    }
}

int Actor_GetFieldSpeed(Actor *actor)
{
    if (g_GameState.flags & GAME_DUNGEON) {
        if (actor->kind == ACTOR_KIND_PLAYER || actor->kind == ACTOR_KIND_SERVANT) {
            if (FieldStatus_GetFlags() & 2)
                return 0x180;
        }
    }
    return 0x100;
}

inline int GetStartMarkerId(Actor *actor)
{
    int id = 0;
    switch (actor->group) {
    case 0:
        id = g_GameState.entryPoint;
        break;
    case 1:
        id = 1;
        break;
    }
    return id;
}

inline float ResolveFrom(Actor *actor, int mode, float angle)
{
    return Actor_ResolveTurnAngle(actor, mode, angle);
}

float Actor_ResolveTurnAngle(Actor *actor, int mode, float angle)
{
    switch (mode) {
    case 0:
        break;
    case 1:
    case 3:
        angle += Actor_GetYaw(actor->leader);
        break;
    case 2:
        angle += Actor_GetYaw(actor->partner);
        break;
    case 4:
        if (actor->flags & ACTOR_IS_MASTER) {
            DesignMarker *marker =
                DesignData_FindStartMarker((DesignData *)BgField_GetDesign(), GetStartMarkerId(actor));
            if (marker)
                angle += marker->rotation.y;
        } else {
            float result = ResolveFrom(actor, 3, angle);
            return result;
        }
        break;
    case 5:
        Actor_TurnToRad(actor, actor->returnYaw, angle);
        actor->flags &= ~0x10u;
        break;
    }
    return angle;
}

void Actor_PlayMotionOf(Actor *actor, Actor *source, int arg, int mode, float value)
{
    if (mode == 13 || 14 == mode) {
        mode = actor->turnSpeed > 0.0f ? 14 : 13;
        if (0.0f == MotionSet_GetLength(actor->motionSet, -1, mode))
            mode = 3;
    }
    MotionSet_PlayFrom(
        actor->motionSet, source->motionSet, arg, mode, source->id, source->settings->flags & 0x40, value);
}

void Actor_PlayMotion(Actor *actor, int motion, int mode, float frame)
{
    Actor_PlayMotionOf(actor, actor, motion, mode, frame);
}

inline void Transform(Pos3W &pos, Mat4Axes &matrix)
{
    Vec4A r, q;
    q.x = pos.x;
    q.y = pos.y;
    q.z = pos.z;
    q.w = 1.0f;
    Vfpu_Mat4TransformVec4(&r, &matrix, &q);
    if (r.w != 0.0f) {
        pos.x = r.x / r.w;
        pos.y = r.y / r.w;
        pos.z = r.z / r.w;
    } else {
        pos.x = r.x;
        pos.y = r.y;
        pos.z = r.z;
    }
}

float Actor_GetStickTurn(Actor *actor, int *out)
{
    Pos3W unit;
    Mat4Axes matrix;
    Pos3W forward, input, normal;
    Camera *view = &g_Camera->camera;
    int moved = 0;
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 1.0f;
    float base = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotY(&matrix, &matrix, base);
    Transform(forward, matrix);
    Normalize(unit, forward);
    forward = unit;
    input.x = 0.0f;
    input.y = 0.0f;
    input.z = 0.0f;
    if (actor->stickX != 0.0f || actor->stickY != 0.0f) {
        input.x = actor->stickX;
        input.z = -actor->stickY;
        moved = 1;
    } else {
        if (actor->buttons[0] & 2) {
            input.x = -1.0f;
            moved = 1;
        } else if (actor->buttons[0] & 1) {
            input.x = 1.0f;
            moved = 1;
        }
        if (actor->buttons[0] & 4) {
            input.z = -1.0f;
            moved = 1;
        } else if (actor->buttons[0] & 8) {
            input.z = 1.0f;
            moved = 1;
        }
    }
    if (!(actor->options & 4) && (actor->speed != 0.0f || actor->acceleration != 0.0f)) {
        if (out) {
            *out = 1;
            return 0.0f;
        }
    } else if (out)
        *out = moved;
    if (moved) {
        Normalize(normal, input);
        Pos3W *cross = &normal;
        input = normal;
        float yaw;
        if (actor->kind != ACTOR_KIND_PLAYER || !(g_StickSteerFlags & STICK_STEER_KEEPS_YAW))
            yaw = Camera_GetYaw(view);
        else
            yaw = g_StickSteerYaw;
        if (!(actor->kind | (g_StickSteerFlags & STICK_STEER_KEEPS_YAW))) {
            if (g_Camera->mode != 1 && g_Camera->smoothFrame < 0x1E)
                yaw = g_Camera->smoothYawGoal;
        }
        Vfpu_Mat4Identity(&matrix);
        sceVfpuMatrix4RotY(&matrix, &matrix, -yaw);
        Transform(input, matrix);
        Normalize(normal, input);
        input = normal;
        yaw = Vfpu_Vec3Dot(&forward, &input);
        if (yaw >= 0.99995f)
            yaw = 1.0f;
        else if (yaw <= -0.99995f)
            yaw = -1.0f;
        yaw = acosf(yaw);
        Vfpu_Vec3Cross(cross, &forward, &input);
        forward = normal;
        if (forward.y < 0.0f)
            yaw = -yaw;
        return yaw;
    }
    return 0.0f;
}

inline float WrapLow(float angle)
{
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

inline float WrapAngle(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else
        angle = WrapLow(angle);
    return angle;
}

void Actor_UpdateSteering(Actor *actor)
{
    int moved = 0;
    int flags = actor->stateFlags;
    GameCamera *camera = g_Camera;
    Camera *view = &camera->camera;
    if (actor->stateFlags & ACTOR_STATE_NO_STEERING)
        return;
    float dt = actor->script.speed * 0.00390625f;
    if (!actor->kind) {
        int useCamera = 1;
        if (camera->modeFrames < 2) {
            g_StickSteerFlags = 0;
            if (camera->prevMode != 1 && camera->prevMode != 6)
                g_StickSteerFlags |= STICK_STEER_USES_CAMERA;
            else {
                if ((actor->stickX != 0.0f || actor->stickY != 0.0f || (actor->buttons[0] & 2) ||
                        (actor->buttons[0] & 1) || (actor->buttons[0] & 4) || (actor->buttons[0] & 8))) {
                    int swap = 0;
                    if (camera->mode == 1 && camera->prevMode == 6)
                        swap = 1;
                    else if (camera->mode == 6 && camera->prevMode == 1)
                        swap = 1;
                    if (swap) {
                        g_StickSteerFlags |= STICK_STEER_KEEPS_YAW;
                        useCamera = 0;
                    } else
                        g_StickSteerFlags |= STICK_STEER_USES_CAMERA;
                } else
                    g_StickSteerFlags |= STICK_STEER_USES_CAMERA;
            }
        } else if (g_StickSteerFlags & STICK_STEER_KEEPS_YAW) {
            if (camera->flags & CAMERA_TURNED_BY_PLAYER)
                g_StickSteerFlags |= STICK_STEER_USES_CAMERA;
            else if ((actor->stickX != 0.0f || actor->stickY != 0.0f || (actor->buttons[0] & 2) ||
                         (actor->buttons[0] & 1) || (actor->buttons[0] & 4) || (actor->buttons[0] & 8)))
                useCamera = 0;
            else {
                g_StickSteerFlags |= STICK_STEER_USES_CAMERA;
                g_StickSteerFlags &= ~STICK_STEER_KEEPS_YAW;
            }
        }
        if (useCamera)
            g_StickSteerYaw = Camera_GetYaw(view);
    }
    if (actor->speed != 0.0f) {
        float turn = Actor_GetStickTurn(actor, &moved);
        if (moved) {
            float base = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
            if (turn * RAD_TO_DEG > actor->maxTurn)
                turn = actor->maxTurn * DEG_TO_RAD;
            else if (turn * RAD_TO_DEG < -actor->maxTurn)
                turn = actor->maxTurn * -DEG_TO_RAD;
            float angle = WrapAngle(turn);
            angle += base;
            angle = WrapAngle(angle);
            Vec4A position;
            Pos3W rotation;
            Mat4Axes matrix;
            float x = actor->pos.x + actor->speed * actor->speedScale * sinf(angle) * dt;
            float z = actor->pos.z + actor->speed * actor->speedScale * cosf(angle) * dt;
            position.x = x;
            position.z = z;
            position.y = actor->pos.y;
            position.w = 1.0f;
            Vfpu_Mat4Identity(&matrix);
            sceVfpuMatrix4RotY(&matrix, &matrix, angle);
            Vfpu_Mat4Translate(&matrix, &matrix, &position);
            memcpy(&actor->right, &matrix, 0x40);
            rotation.x = 0.0f;
            rotation.y = angle;
            rotation.z = 0.0f;
            Actor_SetRotationVec(actor, &rotation);
        }
    }
    actor->speed += actor->acceleration * dt;
}

void Actor_ClearButtons(Actor *actor)
{
    memset(actor->buttons, 0, 0x1C);
}

static inline unsigned char Active(int button)
{
    int active = 0;
    int state = g_Pad.btn[button].pressed;
    if (state == 0 || state == 1)
        active = true;
    return active;
}

void Actor_UpdateButtons(Actor *actor)
{
    int buttons[9] = {3, 5, 2, 4, 9, 10, 11, 6, 7};
    if ((actor->flags & ACTOR_DEFEATED) || (actor->stateFlags & ACTOR_STATE_NO_INPUT)) {
        memset(actor->buttons, 0, 0x1C);
        return;
    }
    actor->buttons[1] = actor->buttons[0];
    actor->buttons[0] = 0;
    actor->stickX = 0.0f;
    actor->stickY = 0.0f;
    unsigned pressed, released;
    if (actor->flags & ACTOR_USES_AI) {
        Actor_UpdateAi(actor);
        unsigned changed = actor->buttons[0] ^ actor->buttons[1];
        pressed = actor->buttons[0] & changed;
        released = actor->buttons[1] & changed;
    } else {
        for (int i = 0; i < 9; ++i) {
            if (Active(buttons[i]))
                actor->buttons[0] |= 1u << i;
        }
        actor->stickX = g_Pad.stickX;
        actor->stickY = g_Pad.stickY;
        unsigned changed = actor->buttons[0] ^ actor->buttons[1];
        pressed = actor->buttons[0] & changed;
        released = actor->buttons[1] & changed;
    }
    actor->buttons[2] = pressed;
    actor->buttons[3] = released;
}

int Actor_GetHpMpChange(Actor *actor, int kind, int parameter, int amount, int current, int maximum)
{
    return amount;
}

inline void Set(Pos3W &pos, float x, float y, float z)
{
    pos.x = x;
    pos.y = y;
    pos.z = z;
}

void Actor_UpdateGround(Actor *actor)
{
    void *mesh = (void *)BgField_GetCollision();
    void *group = BgField_GetCollisionList();
    if (Field_HasFlag(FIELD_NO_OBJECT_COLLISION))
        return;
    if (actor->flags & ACTOR_NO_FIELD_COLLISION)
        return;
    if (!mesh)
        return;
    if (!group)
        return;
    Pos3W from, to, normal;
    Vec4A hit;
    int count;
    float yaw = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
    from.x = actor->pos.x;
    from.y = actor->pos.y + 100.0f;
    from.z = actor->pos.z;
    Set(to, actor->pos.x, actor->pos.y - 100.0f, actor->pos.z);
    actor->onGround = (Addr)(CollisionData_RayCast((CollisionMesh *)mesh, (Vec3WA *)&from, (Vec3WA *)&to, 1, 1, &hit,
        (Vec3WA *)&actor->groundNormal, &actor->groundAttr, 0));
    if (actor->onGround) {
        // Original bug: always true for the area; && was meant.
        if (!Event_Get() && (g_GameState.area != 0x20 || g_GameState.area != 0x21))
            actor->pos.y = hit.y;
    }
    actor->stateFlags &= ~ACTOR_STATE_TOUCHING_WALL;
    int moved = 0;
    if ((actor->options & 0x40) || (actor->stateFlags & ACTOR_STATE_PUSHED)) {
        from.x = actor->pos.x;
        from.y = actor->prevPosition.y;
        from.z = actor->pos.z;
        to = *(Pos3W *)&actor->prevPosition;
        from.y += 0.5f;
        to.y += 0.5f;
        if (CollisionGroup_RayCast(
                (CollisionGroup *)group, (Vec3WA *)&from, (Vec3WA *)&to, 2, &hit, (Vec3WA *)&normal, 0)) {
            actor->pos.x = hit.x + normal.x * actor->settings->width;
            actor->pos.z = hit.z + normal.z * actor->settings->width;
            from.x = actor->pos.x;
            from.y = actor->pos.y + 100.0f;
            from.z = actor->pos.z;
            Set(to, actor->pos.x, actor->pos.y - 100.0f, actor->pos.z);
            actor->onGround = (Addr)(CollisionData_RayCast((CollisionMesh *)mesh, (Vec3WA *)&from, (Vec3WA *)&to, 1, 1,
                &hit, (Vec3WA *)&actor->groundNormal, &actor->groundAttr, 0));
            if (actor->onGround)
                actor->pos.y = hit.y;
        }
    }
    from.x = actor->pos.x;
    from.y = actor->pos.y + 0.6f;
    from.z = actor->pos.z;
    for (int i = 0; i < 2; i++) {
        count = 0;
        hit.w = -99999.9f;
        if (CollisionGroup_SphereCast((CollisionGroup *)group, (Vec3WA *)&from, actor->settings->width, 2, 1, &hit,
                (Vec3WA *)&normal, (Vec3WA *)&count)) {
            normal *= hit.w;
            from.x += normal.x;
            from.z += normal.z;
            moved = 1;
            actor->stateFlags |= ACTOR_STATE_TOUCHING_WALL;
        }
        if (count < 2)
            break;
    }
    if (moved) {
        Vec4A position;
        position.x = from.x;
        position.y = actor->pos.y;
        position.z = from.z;
        position.w = 1.0f;
        Mat4Axes matrix;
        Vfpu_Mat4Identity(&matrix);
        sceVfpuMatrix4RotY(&matrix, &matrix, yaw);
        Vfpu_Mat4Translate(&matrix, &matrix, &position);
        memcpy(&actor->right, &matrix, 0x40);
        actor->position.x = actor->pos.x;
        actor->position.y = actor->pos.y;
        actor->position.z = actor->pos.z;
    }
}

struct R {
    REF(void) effect;
};

void *ActorRef_Ctor(void *rArg)
{
    R *r = (R *)rArg;
    r->effect = 0;
    return r;
}
