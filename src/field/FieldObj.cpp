#include "game/ref.h"
#include "game/addr.h"
#include "game/field_obj.h"
#include "game/field_scene.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/box_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/collision_data_funcs.h"
#include "game/collision_funcs.h"
#include "game/d_list_funcs.h"
#include "game/dlist.h"
#include "game/dungeon_damage_funcs.h"
#include "game/effect.h"
#include "game/effect_system_funcs.h"
#include "game/event_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/field_obj_list.h"
#include "game/field_scene_funcs.h"
#include "game/field_status_funcs.h"
#include "game/field_trap_funcs.h"
#include "game/fixed_pool_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/game_flags.h"
#include "game/game_state_funcs.h"
#include "game/gfx_funcs.h"
#include "game/libc_funcs.h"
#include "game/model.h"
#include "game/model_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/save.h"
#include "game/script.h"
#include "game/script_context.h"
#include "game/script_context_globals.h"
#include "game/script_funcs.h"
#include "game/script_state.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/sphere_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"
#include "game/force_inline.h"
#include "game/game_camera.h"
#include "game/actor_flags.h"
#include "game/collision.h"
#include "game/sound.h"
#include "game/actor_kinds.h"
#include "game/actor_fade.h"
#include "game/ai_events.h"

using namespace vec_ops;

extern "C" {
extern REF(const char) g_TrapNamePrefix;
extern REF(const char) g_DoorNamePrefix1;
extern REF(const char) g_DoorNamePrefix2;
extern REF(const char) g_EnemyFlagNamePrefix;
extern REF(const char) g_WallNamePrefix1;
extern REF(const char) g_WallNamePrefix2;
extern REF(const char) g_WallNamePrefix3;
extern int g_FieldObjDarkenColor;
extern int __vec_delete(void *, int, int, void *, int, int);
extern char D_08A29668[];
extern void __vec_new(void *, int, int, Script *(*)(Script *));
extern void __record_needed_destruction(void *);
}

int FieldObj_InitLists(void)
{
    int *listPtr;
    Addr list;
    int index;

    g_FieldObjPool = (Addr)FixedPool_New(0x420, 0x80);
    index = 0;
    listPtr = (int *)&g_FieldObjLists;
    do {
        list = (Addr)FixedPool_Take((void *)AS_POINTER(g_FieldObjPool));
        *listPtr = list;
        DList_Init((DListNode *)&((FieldObjList *)list)->head);
        index += 1;
        listPtr = (int *)((signed char *)listPtr + 4);
    } while (index < 4);
    return 1;
}

void FieldObj_DeleteAll(void)
{
    for (int i = 0; i < 4; i++) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node = head->next;
        while (node != &g_FieldObjLists[i]->head) {
            FieldObjNode *next = node->next;
            FieldObj_Delete(node->obj);
            node = next;
        }
    }
}

FieldObj *FieldObj_FindById(int id)
{
    int i;
    for (i = 0; i < 4; ++i) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node = head->next;
        while (node != head) {
            FieldObj *obj = node->obj;
            node = node->next;
            if (obj->id == id)
                return obj;
        }
    }
    return 0;
}

FieldObj *FieldObj_FindByName(const char *name, int id)
{
    REF(char) * listPtr;
    int i;
    FieldObjNode *node;
    FieldObj *fieldObj;

    i = 0;
    listPtr = (REF(char) *)g_FieldObjLists;
    do {
        node = ((FieldObjNode *)(*listPtr + 0x230))->next;
        if (node != (FieldObjNode *)(*listPtr + 0x230)) {
            do {
                fieldObj = node->obj;
                node = node->next;
                if (strcmp(fieldObj->name, name) == 0 && fieldObj->id == id)
                    return fieldObj;
            } while (node != (FieldObjNode *)(*listPtr + 0x230));
        }
        i++;
        listPtr++;
    } while (i < 4);
    return 0;
}

// Fields motionPaused, uvPaused, colorPaused and materialPaused of Model.
struct Flags {
    char a, b, c, d;

    void set(char a_, char b_, char c_, char d_)
    {
        a = a_;
        b = b_;
        c = c_;
        d = d_;
    }
};

struct Obj {
    char pad[0x1C0];
    Flags flags;
};

void FieldObj_SetAnimPlaying(const char *name, int id, int playing)
{
    FieldObj *fieldObj = FieldObj_FindByName(name, id);
    if (!fieldObj)
        return;
    Obj *object = ((Obj *)fieldObj->model);
    if (!object)
        return;
    if (playing)
        object->flags.set(0, 0, 0, 0);
    else
        object->flags.set(1, 1, 1, 1);
}

FieldObj *FieldObj_FindByFlags(unsigned int mask, int id)
{
    int i;
    for (i = 0; i < 4; ++i) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node = head->next;
        while (node != head) {
            FieldObj *obj = node->obj;
            node = node->next;
            if ((obj->flags & mask) != 0 && obj->id == id)
                return obj;
        }
    }
    return 0;
}

#define HEAD(l) ((struct FieldObjNode *)AS_POINTER(*(l) + 0x230))

void FieldObj_SetRadiusByName(const char *name, float radius)
{
    int i = 0;
    int *listPtr = (int *)g_FieldObjLists;
    do {
        struct FieldObjNode *node = HEAD(listPtr);
        struct FieldObjNode *next = node->next;
        if (next != node) {
            do {
                struct FieldObj *fieldObj = next->obj;
                next = next->next;
                if (strcmp(fieldObj->name, name) == 0)
                    fieldObj->radius = radius;
            } while (next != HEAD(listPtr));
        }
        i++;
        listPtr++;
    } while (i < 4);
}

void FieldObj_DeleteByFlags(int flags)
{
    for (int i = 0; i < 4; i++) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node = head->next;
        while (node != &g_FieldObjLists[i]->head) {
            FieldObj *obj = node->obj;
            node = node->next;
            if (obj->flags & flags)
                FieldObj_Delete(obj);
        }
    }
}

FieldObj *FieldObj_FindNearest(Vec3WA *pos, int mask, int excl, float *dist)
{
    Vec3WA delta;
    Vec3WA n;
    Vec3WA *pn = &n;
    float best = 99999.0f;
    FieldObj *nearest = 0;
    for (int i = 0; i < 4; i++) {
        FieldObjNode *node = &g_FieldObjLists[i]->head;
        for (FieldObjNode *it = node->next; it != &g_FieldObjLists[i]->head; it = it->next) {
            FieldObj *fieldObj = it->obj;
            if ((fieldObj->flags & mask) && !(fieldObj->flags & excl)) {
                float distVal;
                int gridDist = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), pos, &fieldObj->position);
                if (gridDist == -1 || gridDist < 4) {
                    Sub(n, *pos, fieldObj->position);
                    delta = n;
                    distVal = Length(delta);
                } else {
                    distVal = (float)(gridDist * 4);
                }
                if (distVal < best) {
                    best = distVal;
                    nearest = fieldObj;
                }
            }
        }
    }
    if (dist)
        *dist = best;
    return nearest;
}

int FieldObj_CountByFlags(int mask, int without)
{
    int count = 0;
    int i = 0;
    int *listPtr = (int *)g_FieldObjLists;
    do {
        struct FieldObjNode *node = HEAD(listPtr);
        struct FieldObjNode *next = node->next;
        if (next != node) {
            do {
                int flags = next->obj->flags;
                if ((flags & mask) && !(flags & without))
                    count++;
                next = next->next;
            } while (next != node);
        }
        i++;
        listPtr++;
    } while (i < 4);
    return count;
}

void FieldObj_SetDisabled(const char *name, int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
            node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (strcmp(fieldObj->name, name) == 0 && id == fieldObj->id) {
                if (on == 1)
                    fieldObj->flags |= FIELD_OBJ_DISABLED;
                else
                    fieldObj->flags &= ~FIELD_OBJ_DISABLED;
                FieldObj_Update(fieldObj);
                return;
            }
        }
    }
}

void FieldObj_SetDoor(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *node;
        for (node = ((FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230))->next;
            node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if ((strcmp(fieldObj->name, "door_00") == 0 || strcmp(fieldObj->name, "switchdoor_b_00") == 0 ||
                    strcmp(fieldObj->name, "switchdoor_r_00") == 0 || strcmp(fieldObj->name, "switchdoor_y_00") == 0 ||
                    strcmp(fieldObj->name, "switchdoor_w_00") == 0) &&
                id == fieldObj->id) {
                if (on) {
                    Actor *actor = Actor_FindByKind(ACTOR_KIND_SERVANT);
                    if (actor)
                        actor->aiEvents |= AI_EVENT_DOOR_OPENED;
                    fieldObj->flags |= FIELD_OBJ_USED;
                    Flag_SetDoor(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~FIELD_OBJ_USED;
                    Flag_SetDoor(fieldObj->id, 0);
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        FieldObjNode *node;
        for (node = ((FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230))->next;
            node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if ((strcmp(fieldObj->name, "door_01") == 0 || strcmp(fieldObj->name, "switchdoor_b_01") == 0 ||
                    strcmp(fieldObj->name, "switchdoor_r_01") == 0 || strcmp(fieldObj->name, "switchdoor_y_01") == 0 ||
                    strcmp(fieldObj->name, "switchdoor_w_01") == 0) &&
                id == fieldObj->id) {
                if (on)
                    fieldObj->flags |= FIELD_OBJ_USED;
                else
                    fieldObj->flags &= ~FIELD_OBJ_USED;
            }
        }
    }
}

void FieldObj_ToggleShieldLv1(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
            node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (strcmp(fieldObj->name, "shield_lv1") == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= FIELD_OBJ_USED;
                    Flag_SetShieldLv1(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~FIELD_OBJ_USED;
                    Flag_SetShieldLv1(fieldObj->id, 0);
                }
            }
        }
    }
}

void FieldObj_ToggleShieldLv2(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
            node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (strcmp(fieldObj->name, "shield_lv2") == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= FIELD_OBJ_USED;
                    Flag_SetShieldLv2(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~FIELD_OBJ_USED;
                    Flag_SetShieldLv2(fieldObj->id, 0);
                }
            }
        }
    }
}

void FieldObj_ToggleShieldLv3(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
            node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (strcmp(fieldObj->name, "shield_lv3") == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= FIELD_OBJ_USED;
                    Flag_SetShieldLv3(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~FIELD_OBJ_USED;
                    Flag_SetShieldLv3(fieldObj->id, 0);
                }
            }
        }
    }
}

void FieldObj_ToggleShield(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
            node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (strcmp(fieldObj->name, "shield") == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= FIELD_OBJ_USED;
                    Flag_SetShield(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~FIELD_OBJ_USED;
                    Flag_SetShield(fieldObj->id, 0);
                }
            }
        }
    }
}

void FieldObj_ToggleRaniDoor(int id, int on)
{
    FieldObjNode *node = 0;
    FieldObj *fieldObj = 0;
    int i;
    for (i = 0; i < 4; i++) {
        node = (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
        for (node = node->next; node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
            node = node->next) {
            fieldObj = node->obj;
            if (strcmp(fieldObj->name, "door_rani") == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= FIELD_OBJ_USED;
                    Flag_SetFloorObject(id, 1);
                } else {
                    fieldObj->flags &= ~FIELD_OBJ_USED;
                    Flag_SetFloorObject(id, 0);
                }
            }
        }
    }
}

void FieldObj_ToggleJinakoDoor(int id, int on)
{
    FieldObjNode *head = 0;
    FieldObj *fieldObj = 0;
    int i;
    for (i = 0; i < 4; i++) {
        head = (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
        for (head = head->next; head != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
            head = head->next) {
            fieldObj = head->obj;
            if (strcmp(fieldObj->name, "door_jinako") == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= FIELD_OBJ_USED;
                    Flag_SetJinakoDoor(id, 1);
                } else {
                    fieldObj->flags &= ~FIELD_OBJ_USED;
                    Flag_SetJinakoDoor(id, 0);
                }
            }
        }
    }
}

void FieldObj_SetCheckpointActive(int unused, int on)
{
    FieldObjNode *node = 0;
    FieldObj *fieldObj = 0;
    int i;
    for (i = 0; i < 4; i++) {
        node = (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
        for (node = node->next; node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
            node = node->next) {
            fieldObj = node->obj;
            if (strcmp(fieldObj->name, ("checkpoint")) == 0) {
                if (on)
                    fieldObj->flags |= FIELD_OBJ_USED;
                else
                    fieldObj->flags &= ~FIELD_OBJ_USED;
            }
        }
    }
}

void FieldObj_SetHiddenById(int id, int on)
{
    FieldObjNode *node = 0;
    FieldObj *fieldObj = 0;
    int i;
    for (i = 0; i < 4; i++) {
        node = &g_FieldObjLists[i]->head;
        for (node = node->next; node != &g_FieldObjLists[i]->head; node = node->next) {
            fieldObj = node->obj;
            if (fieldObj && id == fieldObj->id) {
                if (on)
                    fieldObj->drawFlags |= FIELD_OBJ_HIDDEN;
                else
                    fieldObj->drawFlags &= ~FIELD_OBJ_HIDDEN;
            }
        }
    }
}

void FieldObj_DarkenAll(void)
{
    FieldObjNode *node = 0;
    FieldObj *fieldObj = 0;
    int i;
    for (i = 0; i < 4; i++) {
        node = &g_FieldObjLists[i]->head;
        for (node = node->next; node != &g_FieldObjLists[i]->head; node = node->next) {
            fieldObj = node->obj;
            if (fieldObj && strcmp(fieldObj->name, "FIELD_ITEM") != 0)
                FieldObj_StartDarken(fieldObj, 0);
        }
    }
}

void FieldObj_RestoreColorAll(void)
{
    FieldObjNode *node = 0;
    FieldObj *fieldObj = 0;
    int i;
    for (i = 0; i < 4; i++) {
        node = &g_FieldObjLists[i]->head;
        for (node = node->next; node != &g_FieldObjLists[i]->head; node = node->next) {
            fieldObj = node->obj;
            if (fieldObj && strcmp(fieldObj->name, "FIELD_ITEM") != 0)
                FieldObj_StartRestoreColor(fieldObj, 0);
        }
    }
}

void FieldObj_SetSwitch(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
            node = node->next) {
            FieldObj *fieldObj = node->obj;
            if ((strcmp(fieldObj->name, ("switch")) == 0 || strcmp(fieldObj->name, "switch_r") == 0 ||
                    strcmp(fieldObj->name, "switch_y") == 0 || strcmp(fieldObj->name, "switch_b") == 0) &&
                id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= FIELD_OBJ_USED;
                    Flag_SetSwitch(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~FIELD_OBJ_USED;
                    Flag_SetSwitch(fieldObj->id, 0);
                }
            }
        }
    }
}

void FieldObj_UpdateAll(void)
{
    for (int i = 0; i < 4; i++) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node = head->next;
        while (node != &g_FieldObjLists[i]->head) {
            FieldObj *obj = node->obj;
            node = node->next;
            if (!(obj->flags & FIELD_OBJ_UPDATED_LATE) &&
                (!(obj->flags & FIELD_OBJ_STOPS_WHEN_PAUSED) || !g_GameState.pauseMode) &&
                !(obj->flags & FIELD_OBJ_DISABLED)) {
                FieldObj_UpdateMove(obj);
                if (!FieldObj_Update(obj))
                    FieldObj_Delete(obj);
            }
        }
    }
}

void FieldObj_UpdateManual(void)
{
    for (int i = 0; i < 4; i++) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node = head->next;
        while (node != &g_FieldObjLists[i]->head) {
            FieldObj *obj = node->obj;
            node = node->next;
            if ((obj->flags & FIELD_OBJ_UPDATED_LATE) &&
                (!(obj->flags & FIELD_OBJ_STOPS_WHEN_PAUSED) || !g_GameState.pauseMode) &&
                !(obj->flags & FIELD_OBJ_DISABLED)) {
                if (!FieldObj_Update(obj))
                    FieldObj_Delete(obj);
            }
        }
    }
}

struct ANode {
    REF(struct Actor) a;
    REF(struct ANode) next;
};

struct L {
    struct ANode head;
    char p[0x1C10 - 8];
};

struct M {
    char p[0x910];
    struct L l[4];
};

extern "C" {
extern struct M g_ActorMgr;
}

void FieldObj_CollideActors(void)
{
    int i, j;
    if (g_GameState.flags & GAME_BATTLE_PENDING)
        return;
    for (i = 0; i < 4; i++) {
        struct ANode *node = &g_ActorMgr.l[i].head;
        struct ANode *an;
        for (an = node->next; an != node; an = an->next) {
            struct Actor *actor = an->a;
            if (actor->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && actor->fadeStep == ACTOR_FADE_STEPS)
                continue;
            for (j = 0; j < 4; j++) {
                FieldObjNode *node;
                if (i == j)
                    continue;
                for (node = ((FieldObjNode *)(((REF(char) *)g_FieldObjLists)[j] + 0x230))->next;
                    node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[j] + 0x230); node = node->next) {
                    FieldObj *fieldObj = node->obj;
                    if (fieldObj->flags & (FIELD_OBJ_HAS_HIT | FIELD_OBJ_DISABLED))
                        continue;
                    if (fieldObj->flags & FIELD_OBJ_WORKS_IN_EVENTS) {
                        if (actor->kind)
                            continue;
                    } else if (Event_IsActive())
                        continue;
                    if ((fieldObj->flags & FIELD_OBJ_HITS_PLAYER_ONLY) && !(actor->flags & ACTOR_IS_MASTER))
                        continue;
                    if (!(fieldObj->flags & (FIELD_OBJ_TRIGGER | FIELD_OBJ_HITS)))
                        continue;
                    if (!FieldObj_IsActorInside(fieldObj, actor))
                        continue;
                    if (!actor->group)
                        fieldObj->flags |= FIELD_OBJ_TOUCHED_BY_PLAYER;
                    else
                        fieldObj->flags |= FIELD_OBJ_TOUCHED_BY_ENEMY;
                    if (fieldObj->flags & FIELD_OBJ_TRIGGER)
                        fieldObj->flags |= FIELD_OBJ_TRIGGERED;
                    if (fieldObj->flags & FIELD_OBJ_HITS)
                        FieldObj_HitActor(fieldObj, actor);
                }
            }
        }
    }
}

struct Node {
    REF(FieldObj) val;
    REF(Node) next;

    Node *begin() { return next; }

    Node *end() { return this; }
};

typedef struct FieldList {
    char pad00[0x230];
    Node list;
} FieldList;

static inline Vec3A &CollidePairsSub(Vec3A &o, const Vec3A &a, const Vec3A &b)
{
    Vec3A r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
    return o;
}

static inline Vec3A &CollidePairsScale(Vec3A &o, const Vec3A &a, float s)
{
    Vec3A r;
    Vfpu_Vec3Scale(&r, &a, s);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
    return o;
}

static inline Vec3A &CollidePairsAdd(Vec3A &o, const Vec3A &a, const Vec3A &b)
{
    Vec3A r;
    Vfpu_Vec3Add(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
    return o;
}

void FieldObj_CollidePairs(void)
{
    if (Field_HasFlag(FIELD_NO_OBJECT_COLLISION) != 0) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        for (Node *it1 = ((REF(FieldList) *)g_FieldObjLists)[i]->list.begin();
            it1 != ((REF(FieldList) *)g_FieldObjLists)[i]->list.end(); it1 = it1->next) {
            FieldObj *first = it1->val;
            if ((first->flags & (FIELD_OBJ_HAS_HIT | FIELD_OBJ_DISABLED | FIELD_OBJ_HITS_PLAYER_ONLY)) ||
                !(first->flags & FIELD_OBJ_HITS)) {
                continue;
            }
            for (int j = 0; j < 4; j++) {
                if (i == j) {
                    continue;
                }
                for (Node *it2 = ((REF(FieldList) *)g_FieldObjLists)[j]->list.begin();
                    it2 != ((REF(FieldList) *)g_FieldObjLists)[j]->list.end(); it2 = it2->next) {
                    FieldObj *second = it2->val;
                    if ((second->flags & (FIELD_OBJ_HAS_HIT | FIELD_OBJ_DISABLED | FIELD_OBJ_HITS_PLAYER_ONLY)) ||
                        !(second->flags & FIELD_OBJ_HITS)) {
                        continue;
                    }
                    if (FieldObj_IsTouching(first, second)) {
                        Effect *effect = EffectSystem_Create(0x1008000, 1);
                        if (effect) {
                            Vec3A midpoint, halfDelta, delta;
                            CollidePairsSub(delta, (*(Vec3A *)&second->position), (*(Vec3A *)&first->position));
                            CollidePairsScale(halfDelta, delta, 0.5f);
                            CollidePairsAdd(midpoint, (*(Vec3A *)&first->position), halfDelta);
                            Vec3 pos = *(Vec3 *)&midpoint;
                            Vec3 *ppos = &pos;
                            pos.y -= 0.75f;
                            Vec3 rot;
                            Vec3 *prot = &rot;
                            rot.x = 0.0f;
                            rot.y = first->rotation.y;
                            rot.z = 0.0f;
                            effect->position = pos;
                            effect->rotation = rot;
                        }
                        bool b = false;
                        Sound_PlaySeIndex((Sound *)g_Sound, 0x60, b, 0, FULL_VOLUME, CENTER_PAN);
                        first->flags |= FIELD_OBJ_HAS_HIT;
                        second->flags |= FIELD_OBJ_HAS_HIT;
                    }
                }
            }
        }
    }
}

void FieldObj_DrawFirst(void)
{
    int i, j, k;
    if (Field_HasFlag(FIELD_WITHOUT_FLOORS | FIELD_OBJECTS_HIDDEN)) {
        return;
    }
    if ((g_GameState.flags & GAME_FIELD_ACTIVE) == 0) {
        return;
    }
    for (i = 0; i < 0x20; i++) {
        Script *script = &g_FieldObjScripts[i];
        if (script->file) {
            g_FieldObjScripts[i].regs[0] = 0;
            Script_RunAt(&g_FieldObjScripts[i], g_FieldObjScripts[i].frameCode);
        }
    }
    for (j = 0; j < 4; j++) {
        struct FieldObjNode *head = (struct FieldObjNode *)(((REF(char) *)g_FieldObjLists)[j] + 0x230);
        struct FieldObjNode *node;
        for (node = head->next; node != (struct FieldObjNode *)(((REF(char) *)g_FieldObjLists)[j] + 0x230);
            node = node->next) {
            struct FieldObj *fieldObj = node->obj;
            if ((fieldObj->flags & FIELD_OBJ_DISABLED) == 0) {
                if ((fieldObj->drawFlags & FIELD_OBJ_HIDDEN) == 0 &&
                    (fieldObj->drawFlags & FIELD_OBJ_DRAWN_FIRST) != 0) {
                    FieldObj_Draw(fieldObj);
                }
            }
        }
    }
    for (k = 0; k < 0x20; k++) {
        Script *script = &g_FieldObjScripts[k];
        if (script->file) {
            g_FieldObjScripts[k].regs[0] = 1;
            Script_RunAt(&g_FieldObjScripts[k], g_FieldObjScripts[k].frameCode);
        }
    }
}

void FieldObj_DrawNormal(void)
{
    int i, j, k;
    if (Field_HasFlag(FIELD_WITHOUT_FLOORS | FIELD_OBJECTS_HIDDEN)) {
        return;
    }
    if ((g_GameState.flags & GAME_FIELD_ACTIVE) == 0) {
        return;
    }
    for (i = 0; i < 0x20; i++) {
        Script *script = &g_FieldObjScripts[i];
        if (script->file) {
            g_FieldObjScripts[i].regs[0] = 0;
            Script_RunAt(&g_FieldObjScripts[i], g_FieldObjScripts[i].frameCode);
        }
    }
    for (j = 0; j < 4; j++) {
        struct FieldObjNode *head = (struct FieldObjNode *)(((REF(char) *)g_FieldObjLists)[j] + 0x230);
        struct FieldObjNode *node;
        for (node = head->next; node != (struct FieldObjNode *)(((REF(char) *)g_FieldObjLists)[j] + 0x230);
            node = node->next) {
            struct FieldObj *fieldObj = node->obj;
            if ((fieldObj->flags & FIELD_OBJ_DISABLED) == 0) {
                if ((fieldObj->drawFlags & FIELD_OBJ_HIDDEN) == 0 &&
                    (fieldObj->drawFlags & FIELD_OBJ_DRAWN_FIRST) == 0 &&
                    (fieldObj->drawFlags & FIELD_OBJ_DRAWN_LAST) == 0) {
                    FieldObj_Draw(fieldObj);
                }
            }
        }
    }
    for (k = 0; k < 0x20; k++) {
        Script *script = &g_FieldObjScripts[k];
        if (script->file) {
            g_FieldObjScripts[k].regs[0] = 1;
            Script_RunAt(&g_FieldObjScripts[k], g_FieldObjScripts[k].frameCode);
        }
    }
}

void FieldObj_LoadScript(const char *path, int slot)
{
    Script *script = &g_FieldObjScripts[slot];
    if (!path) {
        if (!script->file)
            return;
        Script_PrepareSub(script, ((int *)script->base)[1]);
        Script_Update(script, 0);
        Script_Release(script);
    } else {
        Script_LoadFile(script, path);
        script->exitCode = 0;
        Script_PrepareSub(script, ((int *)script->base)[0]);
        Script_Update(script, 0);
    }
}

typedef struct Sub80 {
    char pad00[8];
    int namesOffset;
} Sub80;

int FieldObj_FindScriptEntry(int unused, const char *name, int *outSlot, int *outIndex)
{
    int i = 0;
    Script *script = &g_FieldObjScripts[i];
    do {
        if (((Sub80 *)script->file)) {
            int j;
            int *namePtr = (int *)(((char *)script->base) + ((Sub80 *)script->file)->namesOffset);
            for (j = 0; *namePtr; j++) {
                if (strcmp(((char *)script->base) + *namePtr, name) == 0) {
                    if (outSlot)
                        *outSlot = i;
                    if (outIndex)
                        *outIndex = j;
                    return 1;
                }
                namePtr++;
            }
        }
        ++i;
        ++script;
    } while (i < 0x20);
    return 0;
}

void FieldObj_SetFlagsByName(const char *name, int flags)
{
    for (int i = 0; i < 4; i++) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node = head->next;
        while (node != &g_FieldObjLists[i]->head) {
            FieldObj *obj = node->obj;
            if (strcmp(obj->name, name) == 0)
                obj->flags |= flags;
            node = node->next;
        }
    }
}

void FieldObj_ClearFlagsByName(const char *name, int flags)
{
    for (int i = 0; i < 4; i++) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node = head->next;
        while (node != &g_FieldObjLists[i]->head) {
            FieldObj *obj = node->obj;
            if (strcmp(obj->name, name) == 0)
                obj->flags &= ~flags;
            node = node->next;
        }
    }
}

int FieldObj_RayCast(Pos3W *from, Pos3W *to, Pos3W *outHit, Pos3W *outNormal)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
            node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (fieldObj && !(fieldObj->flags & (FIELD_OBJ_NO_COLLISION | FIELD_OBJ_DISABLED)) &&
                fieldObj->collisionData && fieldObj->collision &&
                Collision_RayCast(fieldObj->collision, (Vec3WA *)from, (Vec3WA *)to, COLLISION_CAMERA, (Vec4A *)outHit,
                    (Vec3WA *)outNormal, 0))
                return 1;
        }
    }
    return 0;
}

int FieldObj_IsReliefId(int id)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
            node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (id == fieldObj->id && strstr(fieldObj->name, "relief"))
                return 1;
        }
    }
    return 0;
}

int FieldObj_IsShinjiWallOrRoadblock(int id)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node;
        for (node = head->next; node != &g_FieldObjLists[i]->head; node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (id == fieldObj->id) {
                if (strstr(fieldObj->name, "wall_shinji") || strstr(fieldObj->name, "roadclosed"))
                    return 1;
            }
        }
    }
    return 0;
}

int FieldObj_IsEnabledId(int id)
{
    REF(FieldObjList) * area;
    int i;
    for (i = 0, area = g_FieldObjLists; i < 4; ++i, ++area) {
        FieldObjNode *head = &(*area)->head;
        FieldObjNode *node;
        for (node = head->next; node != head; node = node->next) {
            FieldObj *item = node->obj;
            if (id == item->id && !(item->flags & FIELD_OBJ_DISABLED))
                return 1;
        }
    }
    return 0;
}

void FieldObj_PushDrawFlags(int flags)
{
    for (int i = 0; i < 4; i++) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node = head->next;
        while (node != &g_FieldObjLists[i]->head) {
            FieldObj *obj = node->obj;
            obj->savedDrawFlags = obj->drawFlags;
            obj->drawFlags |= flags;
            node = node->next;
        }
    }
}

void FieldObj_PopDrawFlags(void)
{
    for (int i = 0; i < 4; i++) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node = head->next;
        while (node != &g_FieldObjLists[i]->head) {
            FieldObj *obj = node->obj;
            obj->drawFlags = obj->savedDrawFlags;
            node = node->next;
        }
    }
}

void FieldObj_AttachToActor(const char *name, int id, int actorId, int bone)
{
    FieldObj *fieldObj = FieldObj_FindByName(name, id);
    if (!fieldObj)
        return;
    fieldObj->attachActorId = actorId;
    fieldObj->attachBone = bone;
}

void FieldObj_DetachFromActor(const char *name, int id)
{
    FieldObj *fieldObj = FieldObj_FindByName(name, id);
    if (!fieldObj)
        return;
    fieldObj->attachActorId = -1;
    fieldObj->attachBone = -1;
}

int FieldObj_IsTreasure(FieldObj *fieldObj)
{
    if (fieldObj && (strcmp(fieldObj->name, "tresure") == 0 || strcmp(fieldObj->name, "tresure_ccc") == 0))
        return 1;
    return 0;
}

int FieldObj_IsRareTreasure(FieldObj *fieldObj)
{
    if (fieldObj && (strcmp(fieldObj->name, "tresure_rare") == 0 || strcmp(fieldObj->name, "tresure_rare_ccc") == 0))
        return 1;
    return 0;
}

int FieldObj_IsTrap(FieldObj *fieldObj)
{
    if (fieldObj) {
        const char *k = g_TrapNamePrefix;
        if (strncmp(fieldObj->name, k, strlen(k)) == 0)
            return 1;
    }
    return 0;
}

int FieldObj_IsStairs(FieldObj *fieldObj)
{
    if (!fieldObj)
        return 0;
    if (strcmp(fieldObj->name, "stairs_arch") != 0)
        return 0;
    return 1;
}

int FieldObj_IsCheckpoint(FieldObj *fieldObj)
{
    if (!fieldObj)
        return 0;
    if (strcmp(fieldObj->name, "checkpoint") != 0)
        return 0;
    return 1;
}

int FieldObj_IsDoor(FieldObj *fieldObj)
{
    const char *first, *second, *name;
    if (fieldObj && ((first = g_DoorNamePrefix1, name = fieldObj->name, strncmp(name, first, strlen(first)) == 0) ||
                        (second = g_DoorNamePrefix2, strncmp(name, second, strlen(second)) == 0)))
        return 1;
    return 0;
}

int FieldObj_IsRecovery(FieldObj *fieldObj)
{
    if (!fieldObj)
        return 0;
    if (strcmp(fieldObj->name, "recover") != 0)
        return 0;
    return 1;
}

int FieldObj_IsSwitch(FieldObj *fieldObj)
{
    if (fieldObj && strncmp(fieldObj->name, "switch", strlen("switch")) == 0)
        return 1;
    return 0;
}

int FieldObj_IsEnemyFlagObj(FieldObj *fieldObj)
{
    if (fieldObj) {
        const char *k = g_EnemyFlagNamePrefix;
        if (strncmp(fieldObj->name2, k, strlen(k)) == 0)
            return 1;
    }
    return 0;
}

int FieldObj_IsWall(FieldObj *fieldObj)
{
    const char *first, *second, *third, *name;
    if (fieldObj && ((first = g_WallNamePrefix1, name = fieldObj->name, strncmp(name, first, strlen(first)) == 0) ||
                        (second = g_WallNamePrefix2, strncmp(name, second, strlen(second)) == 0) ||
                        (third = g_WallNamePrefix3, strncmp(name, third, strlen(third)) == 0) ||
                        strcmp(name, "wall_shinji") == 0 || strcmp(name, "roadclosed") == 0))
        return 1;
    return 0;
}

int FieldObj_IsMinimapIcon(FieldObj *fieldObj)
{
    if (FieldObj_IsTreasure(fieldObj) || FieldObj_IsRareTreasure(fieldObj) || FieldObj_IsTrap(fieldObj) ||
        FieldObj_IsStairs(fieldObj) || FieldObj_IsCheckpoint(fieldObj) || FieldObj_IsDoor(fieldObj) ||
        FieldObj_IsRecovery(fieldObj) || FieldObj_IsSwitch(fieldObj) || FieldObj_IsEnemyFlagObj(fieldObj) ||
        FieldObj_IsWall(fieldObj))
        return 1;
    return 0;
}

int FieldObj_GetEnemyFlagId(FieldObj *fieldObj)
{
    if (!FieldObj_IsEnemyFlagObj(fieldObj))
        return -1;
    return atoi(fieldObj->name2 + strlen("flag_enemy_"));
}

void FieldObj_Delete(FieldObj *fieldObj)
{
    g_ScriptContext.object = fieldObj;
    Script_RunExit((Script *)fieldObj);
    if (!(fieldObj->flags & FIELD_OBJ_UNLISTED)) {
        DList_Remove(&fieldObj->node);
    }
    FixedPool_Return((char *)AS_POINTER(g_FieldObjPool), (FileTask *)fieldObj);
}

int FieldObj_Update(FieldObj *fieldObj)
{
    int result;
    if ((fieldObj->flags & FIELD_OBJ_NEEDS_ACTIVE_FIELD) && !(g_GameState.flags & GAME_FIELD_ACTIVE)) {
        return 1;
    }
    g_ScriptContext.object = fieldObj;
    g_ScriptContext.actor = fieldObj->actor;
    result = Script_Update((Script *)fieldObj, 0);
    if (fieldObj->attachActorId >= 0) {
        Actor *actor = Actor_FindById(fieldObj->attachActorId);
        if (actor) {
            struct Mat44A mat;
            if (Actor_GetBoneMatrix(actor, fieldObj->attachBone, &mat)) {
                Model *model = fieldObj->model;
                if (model) {
                    struct Vec4A scaleVec;
                    struct Mat44A scaleMat;
                    struct Vec4A *psc = &scaleVec;
                    scaleVec.x = 10.0f;
                    scaleVec.y = 10.0f;
                    scaleVec.z = 10.0f;
                    scaleVec.w = 10.0f;
                    Vfpu_Mat4Identity(&scaleMat);
                    scaleMat.m[0][0] = scaleVec.x;
                    scaleMat.m[1][1] = scaleVec.y;
                    scaleMat.m[2][2] = scaleVec.z;
                    Vfpu_Mat4Mul(&mat, &mat, &scaleMat);
                    *(Mat44A *)&model->matrix = mat;
                }
            }
        }
    }
    return result;
}

void FieldObj_UpdateFade(FieldObj *fieldObj)
{
    float alphaFrom, step, alpha255;
    struct Model *model;
    if (fieldObj->fadeFrames <= 0 || fieldObj->fadeFrame >= fieldObj->fadeFrames)
        return;
    alphaFrom = fieldObj->alphaFrom;
    step = (fieldObj->alphaTo - alphaFrom) / (float)fieldObj->fadeFrames;
    fieldObj->fadeFrame++;
    fieldObj->alpha = alphaFrom + step * (float)fieldObj->fadeFrame;
    if (!((REF(struct Model) *)fieldObj->vars))
        return;
    model = *((REF(struct Model) *)fieldObj->vars);
    if (!model)
        return;
    alpha255 = fieldObj->alpha * 255.0f;
    model->flags |= MODEL_ALPHA_SET;
    model->alpha = (int)alpha255;
}

static inline void SetPos(Model *m, Vec3WA *v)
{
    if (v) {
        m->position.x = v->x;
        m->position.y = v->y;
        m->position.z = v->z;
    }
    Model_BuildMatrix(m);
}

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

void FieldObj_UpdateMove(FieldObj *fieldObj)
{
    if (fieldObj->moveDuration) {
        if (fieldObj->moveTime != fieldObj->moveDuration) {
            struct Vec3WA pos;
            pos.x = fieldObj->moveFrom.x +
                    (fieldObj->moveTo.x - fieldObj->moveFrom.x) / fieldObj->moveDuration * fieldObj->moveTime;
            pos.y = fieldObj->moveFrom.y +
                    (fieldObj->moveTo.y - fieldObj->moveFrom.y) / fieldObj->moveDuration * fieldObj->moveTime;
            pos.z = fieldObj->moveFrom.z +
                    (fieldObj->moveTo.z - fieldObj->moveFrom.z) / fieldObj->moveDuration * fieldObj->moveTime;
            fieldObj->position = pos;
            if (fieldObj->vars && *fieldObj->vars) {
                struct Vec3WA *position = &fieldObj->position;
                SetPos(*fieldObj->vars, position);
            };
        }
        fieldObj->moveTime++;
        fieldObj->moveTime = Clamp(fieldObj->moveDuration, 0, fieldObj->moveTime);
    }
}

void FieldObj_StartMove(FieldObj *fieldObj, Pos3W target, int duration)
{
    (*(Vec3W *)&fieldObj->moveFrom) = (*(Vec3W *)&fieldObj->position);
    (*(Vec3W *)&fieldObj->moveTo) = *(Vec3W *)&target;
    fieldObj->moveTime = 0;
    fieldObj->moveDuration = duration;
}

void FieldObj_SetModelColor(FieldObj *fieldObj, int color)
{
    if (fieldObj->vars && *fieldObj->vars) {
        Model *model = *fieldObj->vars;
        model->color = color;
        model->flags |= MODEL_COLOR_SET;
    }
}

void FieldObj_StartDarken(FieldObj *fieldObj, int duration)
{
    if (fieldObj->vars && *fieldObj->vars) {
        Model *model = *fieldObj->vars;
        if (!duration) {
            FieldObj_SetModelColor(fieldObj, g_FieldObjDarkenColor);
            return;
        }
        fieldObj->colorTime = 0;
        fieldObj->colorDuration = duration;
        fieldObj->colorFrom = model->color;
        fieldObj->colorTo = g_FieldObjDarkenColor;
    }
}

void FieldObj_StartRestoreColor(FieldObj *fieldObj, int duration)
{
    if (fieldObj->vars && *fieldObj->vars) {
        Model *model = *fieldObj->vars;
        if (!duration) {
            FieldObj_SetModelColor(fieldObj, fieldObj->originalColor);
            return;
        }
        fieldObj->colorTime = 0;
        fieldObj->colorDuration = duration;
        fieldObj->colorFrom = model->color;
        fieldObj->colorTo = fieldObj->originalColor;
    }
}

typedef struct S {
    int type;
    float r;
} S;

int FieldObj_IsTouching(FieldObj *fieldObj, FieldObj *fieldObj2)
{
    S *shape1 = ((S *)fieldObj->shape);
    S *shape2;
    if (shape1 == 0)
        return 0;
    shape2 = ((S *)fieldObj2->shape);
    if (shape2 == 0)
        return 0;
    switch (shape1->type) {
    case 0:
    case 1:
        break;
    case 2:
        if (Sphere_Overlaps((const Vec3Copy *)((float *)&fieldObj->position),
                (const Vec3Copy *)((float *)&fieldObj2->position), shape1->r, shape2->r))
            return 1;
        break;
    case 3:
        break;
    }
    return 0;
}

void FieldObj_Draw(FieldObj *fieldObj)
{
    Addr drawCode;
    Addr subDrawCode;
    int index;

    g_ScriptContext.object = fieldObj;
    g_ScriptContext.actor = fieldObj->actor;
    drawCode = (Addr)fieldObj->drawCode;
    if (drawCode != 0) {
        Script_RunAt((Script *)fieldObj, (int *)drawCode);
    }
    index = 0;
    if (index < fieldObj->subScriptCount) {
        do {
            subDrawCode = (Addr)fieldObj->subScripts[index].drawCode;
            if (subDrawCode != 0) {
                Script_RunAt((Script *)fieldObj, (int *)subDrawCode);
            }
            index += 1;
        } while (index < fieldObj->subScriptCount);
    }
}

void FieldObj_SetTakenFlag(FieldObj *fieldObj)
{
    int value;
    value = -1;
    if (fieldObj->id == value) {
        return;
    }
    Flag_SetObjTaken(fieldObj->id, value);
}

void FieldObj_DrawFirstUnlessBarrier(FieldObj *fieldObj)
{
    // Original bug: searches the short name for the full one, so "gpwall_01" is no barrier.
    if (!(fieldObj->name[0] == 0)) {
        Addr match1 = (Addr)strstr((const char *)("roadclosed"), fieldObj->name);
        if (!(match1 != 0)) {
            Addr match2 = (Addr)strstr((const char *)("gpwall"), fieldObj->name);
            if (!(match2 != 0)) {
                fieldObj->drawFlags = (fieldObj->drawFlags | FIELD_OBJ_DRAWN_FIRST);
            }
        }
    }
}

void FieldObj_DestroyScripts(void)
{
    __vec_delete(&g_FieldObjScripts, 0x20, 0xE0, &Script_Dtor, 0, 0);
}

struct Mat {
    Vec4A r[4];
};

struct List {
    DListNode head;

    DListNode *Begin() { return head.next; }

    DListNode *End() { return &head; }
};

inline void Set(Vec3A &v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

void FieldObj_CollideActor(Actor *actor)
{
    if (Field_HasFlag(FIELD_NO_OBJECT_COLLISION))
        return;
    if ((*(int *)&actor->flags) & ACTOR_NO_FIELD_COLLISION)
        return;
    for (int k = 0; k < 4; k++) {
        for (DListNode *nd = (*(List *)&g_FieldObjLists[k]->head).Begin();
            nd != (*(List *)&g_FieldObjLists[k]->head).End(); nd = nd->next) {
            FieldObj *fieldObj = (FieldObj *)nd->data;
            if (!fieldObj)
                continue;
            if ((*(int *)&fieldObj->flags) & (FIELD_OBJ_NO_COLLISION | FIELD_OBJ_DISABLED))
                continue;
            if (!fieldObj->collisionData)
                continue;
            if (!fieldObj->collision)
                continue;
            Vec3A from, to, normal;
            Vec4A hit;
            int count;
            float yaw = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
            from.x = actor->pos.x;
            from.y = actor->pos.y + 100.0f;
            from.z = actor->pos.z;
            Set(to, actor->pos.x, actor->pos.y - 100.0f, actor->pos.z);
            actor->stateFlags &= ~ACTOR_STATE_TOUCHING_WALL;
            int moved = 0;
            if ((actor->options & 0x40) || (actor->stateFlags & ACTOR_STATE_PUSHED)) {
                from.x = actor->pos.x;
                from.y = actor->prevPosition.y;
                from.z = actor->pos.z;
                to = (*(Vec3A *)&actor->prevPosition);
                from.y += 0.5f;
                to.y += 0.5f;
                if (Collision_RayCast(fieldObj->collision, (Vec3WA *)&from, (Vec3WA *)&to, COLLISION_WALL, &hit,
                        (Vec3WA *)&normal, 0)) {
                    actor->pos.x = hit.x + normal.x * actor->settings->width;
                    actor->pos.z = hit.z + normal.z * actor->settings->width;
                    from.x = actor->pos.x;
                    from.y = actor->pos.y + 100.0f;
                    from.z = actor->pos.z;
                    Set(to, actor->pos.x, actor->pos.y - 100.0f, actor->pos.z);
                    actor->onGround = (Addr)CollisionData_RayCast((CollisionMesh *)fieldObj->collisionData,
                        (Vec3WA *)&from, (Vec3WA *)&to, COLLISION_FLOOR, 1, &hit, (Vec3WA *)&actor->groundNormal,
                        &actor->groundAttr, 0);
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
                if (Collision_SphereCast(fieldObj->collision, (Vec3WA *)&from, COLLISION_WALL, 1, &hit,
                        (Vec3WA *)&normal, (Addr)&count, actor->settings->width)) {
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
                Vec4A pos;
                pos.x = from.x;
                pos.y = actor->pos.y;
                pos.z = from.z;
                pos.w = 1.0f;
                Mat matrix;
                Vfpu_Mat4Identity(&matrix);
                sceVfpuMatrix4RotY(&matrix, &matrix, yaw);
                Vfpu_Mat4Translate(&matrix, &matrix, &pos);
                memcpy(((Mat *)&actor->right), &matrix, 0x40);
                actor->position.x = actor->pos.x;
                actor->position.y = actor->pos.y;
                actor->position.z = actor->pos.z;
            }
        }
    }
}

void FieldObj_UpdateSinking(FieldObj *fieldObj)
{
    Mat44A m;
    void *mdl = fieldObj->model;
    int ids[3] = {5, 6, 7};
    int one[1] = {9};
    Vec3 a, b;
    int effectId, boneCount;
    int *boneIds;
    if (mdl && !Field_HasFlag(FIELD_WITHOUT_FLOORS)) {
        Vfpu_Mat4Identity(&m);
        switch (fieldObj->kind) {
        case 0x17:
            effectId = 0x222600B;
            Model_GetBoneWorldMatrix((Model *)mdl, (void *)4, &m);
            boneIds = ids;
            boneCount = 3;
            break;
        case 0x18:
            effectId = 0x222600C;
            Model_GetBoneWorldMatrix((Model *)mdl, (void *)9, &m);
            boneIds = one;
            boneCount = 1;
            break;
        default:
            return;
        }
        switch (fieldObj->state) {
        case 0:
            if (m.m[3][1] - fieldObj->position.y > 0.0f) {
                fieldObj->state = 1;
                if (fieldObj->kind == 0x18) {
                    for (int i = 0; i < boneCount; i++) {
                        Effect *effect = EffectSystem_Create(effectId, 1);
                        if (effect) {
                            Model_GetBoneWorldMatrix((Model *)mdl, (void *)AS_POINTER(boneIds[i]), &m);
                            a.x = m.m[3][0];
                            a.y = fieldObj->position.y;
                            a.z = m.m[3][2];
                            effect->position = a;
                        }
                    }
                }
            }
            break;
        case 1:
            if (m.m[3][1] - fieldObj->position.y < 0.0f) {
                fieldObj->state = 0;
                for (int i = 0; i < boneCount; i++) {
                    Effect *effect = EffectSystem_Create(effectId, 1);
                    if (effect) {
                        Model_GetBoneWorldMatrix((Model *)mdl, (void *)AS_POINTER(boneIds[i]), &m);
                        b.x = m.m[3][0];
                        b.y = fieldObj->position.y;
                        b.z = m.m[3][2];
                        effect->position = b;
                    }
                }
            }
            break;
        }
    }
}

FieldObj *FieldObj_New(FieldObjList *list, int scriptId, int kind, const Vec3WA *position, const Vec3WA *scale,
    const Vec3WA *rotation, int flags, Model *model)
{
    FieldObj *fieldObj = (FieldObj *)FixedPool_Take((void *)AS_POINTER(g_FieldObjPool));
    Script *subs;
    int i;
    if (fieldObj) {
        memset(fieldObj, 0, sizeof(FieldObj));
        fieldObj->flags = flags;
        fieldObj->drawFlags = 0;
        fieldObj->kind = kind;
        fieldObj->scriptId = scriptId;
        fieldObj->id = -1;
        fieldObj->markerId = -1;
        fieldObj->serial = GameState_NextSerial();
        fieldObj->model = model;
        fieldObj->hitParams[0] = -1;
        fieldObj->hitParams[1] = -1;
        fieldObj->hitParams[2] = -1;
        fieldObj->effectKind = -1;
        fieldObj->effectAmount = -1;
        fieldObj->effectOptions[0] = -1;
        fieldObj->effectOptions[1] = -1;
        fieldObj->effectParam = -1;
        fieldObj->attachActorId = -1;
        fieldObj->attachBone = -1;
        fieldObj->position = *position;
        fieldObj->scale = *scale;
        fieldObj->rotation = *rotation;
        fieldObj->shape = 0;
        fieldObj->scriptBase = g_FieldObjScripts[scriptId].base;
        fieldObj->owner = fieldObj;
        fieldObj->frameCode = 0;
        fieldObj->drawCode = 0;
        fieldObj->drawDistance = 25.0f;
        fieldObj->alpha = 1.0f;
        fieldObj->alphaFrom = 0.0f;
        fieldObj->alphaTo = 0.0f;
        fieldObj->radius = 0.5f;
        fieldObj->actor = 0;
        fieldObj->fadeFrame = 0;
        fieldObj->fadeFrames = 0;
        fieldObj->collisionData = 0;
        fieldObj->collision = 0;
        subs = (Script *)(fieldObj + 1);
        fieldObj->subScripts = subs;
        fieldObj->subScriptCount = 2;
        fieldObj->speed = 0x100;
        for (i = 0; i < fieldObj->subScriptCount; i++) {
            fieldObj->subScripts[i].pc = 0;
            fieldObj->subScripts[i].owner = (Script *)fieldObj;
            fieldObj->subScripts[i].base = fieldObj->scriptBase;
            fieldObj->subScripts[i].frameCode = 0;
            fieldObj->subScripts[i].drawCode = 0;
            fieldObj->subScripts[i].speed = 0x100;
        }
        REF(Model) *vars = (REF(Model) *)(subs + 2);
        fieldObj->varCount = 8;
        fieldObj->vars = vars;
        Script_PrepareSub((Script *)fieldObj, (Addr)((REF(void) *)(fieldObj->scriptBase + 0xC))[kind]);
        if (!(flags & FIELD_OBJ_UNLISTED)) {
            fieldObj->node.data = fieldObj;
            DList_InsertBefore((DListNode *)&list->head, &fieldObj->node);
        }
    }
    return fieldObj;
}

FORCE_INLINE void ApplyHitEffect(FieldObj *fieldObj, Actor *actor)
{
    int damage = Actor_ApplyHpMpEffect(actor, fieldObj->effectKind, fieldObj->effectAmount, fieldObj->effectParam);
    DungeonDamage_Show(&actor->position, damage, -1, 0, 0);
    if ((((int)actor->flags) & ACTOR_IS_MASTER) && actor->partner) {
        damage =
            Actor_ApplyHpMpEffect(actor->partner, fieldObj->effectKind, fieldObj->effectAmount, fieldObj->effectParam);
        DungeonDamage_Show(&actor->partner->position, damage, -1, 0, 0);
    }
}

FORCE_INLINE void DrainMp(Actor *actor)
{
    Chara_AddMpRatio(actor, -0.13f);
    DungeonDamage_Show(&actor->position, (Chara_GetMaxMp(actor) * -0.13f), -1, 0, 0);
    if (actor->partner) {
        Chara_AddHpRatio(actor->partner, -0.13f);
        DungeonDamage_Show(&actor->partner->position, (Chara_GetMaxHp(actor->partner) * -0.13f), -1, 0, 0);
        Chara_AddMpRatio(actor->partner, -0.13f);
    }
}

FORCE_INLINE void StartBlink(Actor *actor)
{
    actor->blinkTime = 0x96;
    if ((((int)actor->flags) & ACTOR_IS_MASTER) && actor->partner)
        actor->partner->blinkTime = 0x96;
}

FORCE_INLINE void TellAiOfHit(Actor *actor)
{
    if (((int)actor->stateFlags) & (ACTOR_STATE_INVISIBLE | ACTOR_STATE_UNTARGETABLE)) {
        if (((int)actor->flags) & ACTOR_IS_PARTNER) {
            if (actor->leader)
                actor->leader->aiEvents |= AI_EVENT_HIT_WHILE_UNTARGETABLE;
        } else {
            actor->aiEvents |= AI_EVENT_HIT_WHILE_UNTARGETABLE;
        }
    }
}

FORCE_INLINE void SetReactions(Actor *actor, int stateFlags, int reactions)
{
    actor->stateFlags |= stateFlags;
    actor->reactions = reactions;
    if ((((int)actor->flags) & ACTOR_IS_MASTER) && actor->partner) {
        actor->partner->stateFlags |= stateFlags;
        actor->partner->reactions = reactions;
    }
}

FORCE_INLINE void KeepPartnerAlive(Actor *actor)
{
    if ((((int)actor->flags) & ACTOR_IS_MASTER) && actor->partner && Chara_GetHp(actor->partner) <= 0)
        Chara_SetHp(actor->partner, 1);
}

void FieldObj_HitActor(FieldObj *fieldObj, Actor *actor)
{
    int reactions = 0, stateFlags = 0;
    if (((int)actor->flags) & ACTOR_IS_PARTNER)
        return;
    if (Actor_HasHitId(actor, fieldObj->serial))
        return;
    if (actor->kind && !CharaId_IsEnemy(actor->id))
        return;
    if (strstr(actor->name, "E_RED_"))
        return;
    if ((fieldObj->flags & FIELD_OBJ_HITS_PLAYER_ONLY) && actor->group)
        return;
    if (!(fieldObj->flags & FIELD_OBJ_HITS_UNTARGETABLE)) {
        if (!Actor_IsTargetable(actor, 1))
            return;
        if (actor->id == 0x72)
            return;
    }
    if (fieldObj->effectKind != -1) {
        ApplyHitEffect(fieldObj, actor);
    }
    switch (fieldObj->effectKind) {
    case -1:
        if (fieldObj->actor) {
            if (!Actor_RollPartnerGuard(actor)) {
                if (actor->kind == ACTOR_KIND_PLAYER) {
                    DrainMp(actor);
                }
                FieldTrap_ShowBlast(actor);
                reactions = 9;
                stateFlags = ACTOR_STATE_HAS_REACTION;
            } else {
                Actor_SwapWithPartner(((char *)&fieldObj->position), ((char *)&fieldObj->actor->position), actor);
                FieldTrap_ShowHit(actor);
                stateFlags = ACTOR_STATE_HAS_FORCED_ACTION;
            }
            ActorMgr_RequestHidden(0, 0xF, 0);
        }
        break;
    case 0x1D:
        reactions = 1;
        stateFlags = ACTOR_STATE_HAS_REACTION;
        switch (fieldObj->hitKind) {
        case 0:
            reactions = 0x11;
            break;
        case 1:
            reactions = 0x21;
            break;
        }
        actor->autoBattleTimer -= 2;
        break;
    }
    if (stateFlags) {
        if (!(stateFlags & ACTOR_STATE_HAS_FORCED_ACTION)) {
            if (((int)actor->flags) & (ACTOR_IS_MASTER | ACTOR_IS_PARTNER)) {
                StartBlink(actor);
            }
            TellAiOfHit(actor);
        }
        if (fieldObj->flags & FIELD_OBJ_HITS_PLAYER_ONLY) {
            GameCamera_StartShakeEx((GameCamera *)((Addr)g_Camera), CAMERA_SHAKE_RANDOM_NO_RETURN, 0x1E, 0.0f, 1.25f,
                0.75f, 0.75f, 100.0f, 100.0f);
        } else if (actor->kind) {
            Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
            if (player) {
                if (Chara_GetLevel(player) - Chara_GetLevel(actor) >= 5) {
                    if (!(*((int *)actor->settings) & 0x8000)) {
                        actor->flags |= ACTOR_DEFEATED;
                        Actor_SetAction(actor, 17, 0);
                    }
                    goto end;
                } else if (fieldObj->actor && !fieldObj->actor->group && (FieldStatus_GetFlags() & 0x80)) {
                    actor->safeTime = 0xE1;
                    reactions |= 0x40;
                    FieldTrap_SpawnStun(actor);
                } else {
                    actor->safeTime = 0x96;
                    FieldTrap_SpawnStun(actor);
                }
                if ((((int)actor->flags) & ACTOR_IS_MASTER) && actor->partner) {
                    actor->partner->safeTime = actor->safeTime;
                    FieldTrap_SpawnStun(actor->partner);
                }
            }
        }
    end:
        SetReactions(actor, stateFlags, reactions);
        KeepPartnerAlive(actor);
    }
    if (fieldObj->flags & FIELD_OBJ_HITS_UNTARGETABLE)
        actor->aiEvents |= AI_EVENT_HIT_UNTARGETABLE;
    else if (fieldObj->flags & FIELD_OBJ_HITS_PLAYER_ONLY)
        actor->aiEvents |= AI_EVENT_HIT_PLAYER_ONLY;
    fieldObj->flags |= FIELD_OBJ_HAS_HIT;
    Actor_AddHitId(actor, fieldObj->serial);
}

void FieldObj_InitStatic(void)
{
    __vec_new(g_FieldObjScripts, 0x20, sizeof(Script), Script_Init);
    __record_needed_destruction(D_08A29668);
}

void FieldObj_UpdateIfRunning(void)
{
    if ((*(int *)&g_GameState) != 0) {
        return;
    }
    FieldObj_UpdateManual();
}

void FieldObj_ToggleChocolate(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((REF(char) *)g_FieldObjLists)[i] + 0x230);
            node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (strcmp(fieldObj->name, "chocolat_00") == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= FIELD_OBJ_USED;
                    Flag_SetObject(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~FIELD_OBJ_USED;
                    Flag_SetObject(fieldObj->id, 0);
                }
            }
        }
    }
}

void FieldObj_SetPosByName(const char *name, int id, Pos3W pos)
{
    FieldObjNode *node = 0;
    FieldObj *fieldObj = 0;
    int i;
    for (i = 0; i < 4; i++) {
        node = &g_FieldObjLists[i]->head;
        for (node = node->next; node != &g_FieldObjLists[i]->head; node = node->next) {
            fieldObj = node->obj;
            if (fieldObj && strcmp(fieldObj->name, name) == 0 && fieldObj->id == id) {
                FieldObj_SetPos(fieldObj, pos);
                break;
            }
        }
    }
}

void FieldObj_DrawLast(void)
{
    int index;
    int drawFlags;
    FieldObjNode *head;
    FieldObj *fieldObj;
    FieldObjNode *node;

    if ((Field_HasFlag(FIELD_WITHOUT_FLOORS | FIELD_OBJECTS_HIDDEN) == 0) && (g_GameState.flags & GAME_FIELD_ACTIVE)) {
        for (index = 0; index < 4; index++) {
            head = &g_FieldObjLists[index]->head;
            node = head->next;
            if (node != head) {
                do {
                    fieldObj = node->obj;
                    if (!(fieldObj->flags & FIELD_OBJ_DISABLED)) {
                        drawFlags = fieldObj->drawFlags;
                        if (!(drawFlags & FIELD_OBJ_HIDDEN) && (drawFlags & FIELD_OBJ_DRAWN_LAST)) {
                            FieldObj_Draw(fieldObj);
                        }
                    }
                    node = node->next;
                } while (node != &g_FieldObjLists[index]->head);
            }
        }
    }
}

static inline void SetPos(Model *model, const Pos3W *v)
{
    if (v) {
        model->position.x = v->x;
        model->position.y = v->y;
        model->position.z = v->z;
    }
}

void FieldObj_SetPos(FieldObj *fieldObj, Pos3W pos)
{
    if (*fieldObj->vars) {
        (*(Pos3W *)&fieldObj->moveFrom) = (*(Pos3W *)&fieldObj->moveTo) = Pos3W(0.0f, 0.0f, 0.0f);
        fieldObj->moveTime = 0;
        fieldObj->moveDuration = 0;
        Model *model = *fieldObj->vars;
        (*(Pos3W *)&fieldObj->position) = pos;
        SetPos(model, &pos);
        Model_BuildMatrix(model);
    }
}

struct Shape {
    int type;
    Vec3 pts[8];
};

#define SET_VEC(v, p)                                                                                                  \
    v.x = p.x;                                                                                                         \
    v.y = p.y;                                                                                                         \
    v.z = p.z;
#define DEG2RAD(d) ((d) * 0.017453292f)
#define TEST_EDGES(n)                                                                                                  \
    for (int i = 0; i < n; i += 2) {                                                                                   \
        SET_VEC(a, s->pts[i])                                                                                          \
        SET_VEC(b, s->pts[i + 1])                                                                                      \
        if (Box_ContainsPoint((Vec3 *)&pos, (Vec3 *)&a, (Vec3 *)&b, &m))                                               \
            return 1;                                                                                                  \
    }

int FieldObj_IsActorInside(FieldObj *fieldObj, Actor *actor)
{
    Vec4A pos;
    Actor_GetPos(actor, &pos);
    if (fieldObj->shape) {
        switch (((Shape *)fieldObj->shape)->type) {
        case 0: {
            Shape *s = (Shape *)fieldObj->shape;
            Vec4A a, b, t;
            Mat44A m;
            Vfpu_Mat4Identity(&m);
            sceVfpuMatrix4RotY(&m, &m, DEG2RAD(fieldObj->rotation.y));
            SET_VEC(t, fieldObj->position)
            t.w = 1.0f;
            Vfpu_Mat4Translate(&m, &m, &t);
            SET_VEC(a, s->pts[0])
            SET_VEC(b, s->pts[1])
            if (Box_ContainsPoint((Vec3 *)&pos, (Vec3 *)&a, (Vec3 *)&b, &m))
                return 1;
            break;
        }
        case 1: {
            Shape *s = (Shape *)fieldObj->shape;
            Mat44A m;
            Vec4A a, b, t;
            Vfpu_Mat4Identity(&m);
            Gfx_SetWorldMatrix(&m);
            sceVfpuMatrix4RotY(&m, &m, DEG2RAD(fieldObj->rotation.y));
            SET_VEC(t, fieldObj->position)
            t.w = 1.0f;
            Vfpu_Mat4Translate(&m, &m, &t);
            TEST_EDGES(4)
            break;
        }
        case 2: {
            Shape *s = (Shape *)fieldObj->shape;
            pos.y += 0.75f;
            if (Sphere_Overlaps((const Vec3Copy *)&pos, (const Vec3Copy *)&fieldObj->position, actor->settings->radius,
                    s->pts[0].x))
                return 1;
            break;
        }
        case 3: {
            Shape *s = (Shape *)fieldObj->shape;
            Mat44A m;
            Vec4A a, b, t;
            Vfpu_Mat4Identity(&m);
            Gfx_SetWorldMatrix(&m);
            sceVfpuMatrix4RotY(&m, &m, DEG2RAD(fieldObj->rotation.y));
            SET_VEC(t, fieldObj->position)
            t.w = 1.0f;
            Vfpu_Mat4Translate(&m, &m, &t);
            TEST_EDGES(8)
            break;
        }
        }
    }
    return 0;
}

void FieldObj_MoveByName(const char *name, int id, Pos3W pos, int duration)
{
    FieldObjNode *node = 0;
    FieldObj *fieldObj = 0;
    int i;
    for (i = 0; i < 4; i++) {
        node = &g_FieldObjLists[i]->head;
        for (node = node->next; node != &g_FieldObjLists[i]->head; node = node->next) {
            fieldObj = node->obj;
            if (fieldObj && strcmp(fieldObj->name, name) == 0 && fieldObj->id == id) {
                FieldObj_StartMove(fieldObj, pos, duration);
                break;
            }
        }
    }
}
