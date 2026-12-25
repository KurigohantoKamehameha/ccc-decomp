#include "game/field_obj.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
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
#include "game/game_flags.h"
#include "game/game_state_funcs.h"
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
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

extern "C" {
extern char D_089BD998[1];
extern char D_089BD9A0[1];
extern char D_089BD9B0[1];
extern char D_089BD9C0[1];
extern char D_089BD9D0[1];
extern char D_089BD9E0[1];
extern char D_089BD9E8[1];
extern char D_089BD9F8[1];
extern char D_089BDA08[1];
extern char D_089BDA18[1];
extern char D_089BDA34[1];
extern char D_089BDA40[1];
extern char D_089BDA4C[1];
extern char D_089BDA58[1];
extern char D_089BDA60[1];
extern char D_089BDA6C[1];
extern char D_089BDA98[1];
extern char D_089BDAA4[1];
extern char D_089BDAB0[1];
extern char D_089BDABC[1];
extern char D_089BDB14[];
extern char D_089BDB1C[];
extern char D_089BDB28[];
extern char D_089BDB38[];
extern const char *D_08A2964C;
extern char D_089BDB54[];
extern const char *D_08A29650;
extern const char *D_08A29654;
extern char D_089BDB74[];
extern const char *D_08A29658;
extern const char *D_08A2965C;
extern const char *D_08A29660;
extern const char *D_08A29664;
extern char D_089BDB7C[];
extern int D_08A29648;
extern char D_089BDB98[];
extern int __vec_delete(void *, int, int, void *, int, int);
int CollisionData_RayCast(void *, Vec3A *, Vec3A *, int, int, Vec4A *, Vec3A *, int *, int);
extern const char D_089BDBCC[1];
void GameCamera_StartShakeEx(int, float, int, int, float, float, float, float, float);
extern char D_08A29668[];
extern void __vec_new(void *, int, int, Script *(*)(Script *));
extern void __record_needed_destruction(void *);
}

int FieldObj_InitLists(void)
{
    int *var_s0;
    int temp_v0;
    int var_s1;

    g_FieldObjPool = (int)FixedPool_New(0x420, 0x80);
    var_s1 = 0;
    var_s0 = (int *)&g_FieldObjLists;
    do {
        temp_v0 = (int)FixedPool_Take((void *)g_FieldObjPool);
        *var_s0 = temp_v0;
        DList_Init((DListNode *)(temp_v0 + 0x230));
        var_s1 += 1;
        var_s0 = (int *)((signed char *)var_s0 + 4);
    } while (var_s1 < 4);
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
    char **w;
    int i;
    FieldObjNode *node;
    FieldObj *fieldObj;

    i = 0;
    w = (char **)g_FieldObjLists;
    do {
        node = ((FieldObjNode *)(*w + 0x230))->next;
        if (node != (FieldObjNode *)(*w + 0x230)) {
            do {
                fieldObj = node->obj;
                node = node->next;
                if (strcmp(fieldObj->name, name) == 0 && fieldObj->id == id)
                    return fieldObj;
            } while (node != (FieldObjNode *)(*w + 0x230));
        }
        i++;
        w++;
    } while (i < 4);
    return 0;
}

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

void FieldObj_SetHidden(const char *name, int id, int hide)
{
    FieldObj *fieldObj = FieldObj_FindByName(name, id);
    if (!fieldObj)
        return;
    Obj *object = ((Obj *)fieldObj->model);
    if (!object)
        return;
    if (hide)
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

#define HEAD(l) ((struct FieldObjNode *)(*(l) + 0x230))

void FieldObj_SetRadiusByName(const char *name, float v)
{
    int i = 0;
    int *l = (int *)g_FieldObjLists;
    do {
        struct FieldObjNode *node = HEAD(l);
        struct FieldObjNode *next = node->next;
        if (next != node) {
            do {
                struct FieldObj *fieldObj = next->obj;
                next = next->next;
                if (strcmp(fieldObj->name, name) == 0)
                    fieldObj->radius = v;
            } while (next != HEAD(l));
        }
        i++;
        l++;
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
    Vec3WA d;
    Vec3WA n;
    Vec3WA *pn = &n;
    float best = 99999.0f;
    FieldObj *ret = 0;
    for (int i = 0; i < 4; i++) {
        FieldObjNode *node = &g_FieldObjLists[i]->head;
        for (FieldObjNode *it = node->next; it != &g_FieldObjLists[i]->head; it = it->next) {
            FieldObj *fieldObj = it->obj;
            if ((fieldObj->flags & mask) && !(fieldObj->flags & excl)) {
                float len;
                int t = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), pos, &fieldObj->position);
                if (t == -1 || t < 4) {
                    Sub(n, *pos, fieldObj->position);
                    d = n;
                    len = Length(d);
                } else {
                    len = (float)(t * 4);
                }
                if (len < best) {
                    best = len;
                    ret = fieldObj;
                }
            }
        }
    }
    if (dist)
        *dist = best;
    return ret;
}

int FieldObj_CountByFlags(int m1, int m2)
{
    int n = 0;
    int i = 0;
    int *l = (int *)g_FieldObjLists;
    do {
        struct FieldObjNode *node = HEAD(l);
        struct FieldObjNode *next = node->next;
        if (next != node) {
            do {
                int f = next->obj->flags;
                if ((f & m1) && !(f & m2))
                    n++;
                next = next->next;
            } while (next != node);
        }
        i++;
        l++;
    } while (i < 4);
    return n;
}

void FieldObj_SetDisabled(const char *name, int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (strcmp(fieldObj->name, name) == 0 && id == fieldObj->id) {
                if (on == 1)
                    fieldObj->flags |= 0x10000;
                else
                    fieldObj->flags &= ~0x10000;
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
        for (node = ((FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230))->next;
            node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if ((strcmp(fieldObj->name, D_089BD998) == 0 || strcmp(fieldObj->name, D_089BD9A0) == 0 ||
                    strcmp(fieldObj->name, D_089BD9B0) == 0 || strcmp(fieldObj->name, D_089BD9C0) == 0 ||
                    strcmp(fieldObj->name, D_089BD9D0) == 0) &&
                id == fieldObj->id) {
                if (on) {
                    Actor *actor = Actor_FindByKind(1);
                    if (actor)
                        actor->aiEvents |= 0x2000;
                    fieldObj->flags |= 0x20;
                    Flag_SetDoor(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~0x20;
                    Flag_SetDoor(fieldObj->id, 0);
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        FieldObjNode *node;
        for (node = ((FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230))->next;
            node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if ((strcmp(fieldObj->name, D_089BD9E0) == 0 || strcmp(fieldObj->name, D_089BD9E8) == 0 ||
                    strcmp(fieldObj->name, D_089BD9F8) == 0 || strcmp(fieldObj->name, D_089BDA08) == 0 ||
                    strcmp(fieldObj->name, D_089BDA18) == 0) &&
                id == fieldObj->id) {
                if (on)
                    fieldObj->flags |= 0x20;
                else
                    fieldObj->flags &= ~0x20;
            }
        }
    }
}

void FieldObj_ToggleShieldLv1(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (strcmp(fieldObj->name, D_089BDA34) == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= 0x20;
                    Flag_SetShieldLv1(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~0x20;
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
        FieldObjNode *head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (strcmp(fieldObj->name, D_089BDA40) == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= 0x20;
                    Flag_SetShieldLv2(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~0x20;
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
        FieldObjNode *head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (strcmp(fieldObj->name, D_089BDA4C) == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= 0x20;
                    Flag_SetShieldLv3(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~0x20;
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
        FieldObjNode *head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (strcmp(fieldObj->name, D_089BDA58) == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= 0x20;
                    Flag_SetShield(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~0x20;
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
        node = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        for (node = node->next; node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            fieldObj = node->obj;
            if (strcmp(fieldObj->name, D_089BDA60) == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= 0x20;
                    Flag_SetFloorObject(id, 1);
                } else {
                    fieldObj->flags &= ~0x20;
                    Flag_SetFloorObject(id, 0);
                }
            }
        }
    }
}

void FieldObj_ToggleJinakoDoor(int n0, int zz22)
{
    FieldObjNode *head = 0;
    FieldObj *fieldObj = 0;
    int i;
    for (i = 0; i < 4; i++) {
        head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        for (head = head->next; head != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); head = head->next) {
            fieldObj = head->obj;
            if (strcmp(fieldObj->name, D_089BDA6C) == 0 && n0 == fieldObj->id) {
                if (zz22) {
                    fieldObj->flags |= 0x20;
                    Flag_SetJinakoDoor(n0, 1);
                } else {
                    fieldObj->flags &= ~0x20;
                    Flag_SetJinakoDoor(n0, 0);
                }
            }
        }
    }
}

void FieldObj_SetCheckpointActive(int id, int on)
{
    FieldObjNode *node = 0;
    FieldObj *fieldObj = 0;
    int i;
    for (i = 0; i < 4; i++) {
        node = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        for (node = node->next; node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            fieldObj = node->obj;
            if (strcmp(fieldObj->name, ((char *)D_089BDA78)) == 0) {
                if (on)
                    fieldObj->flags |= 0x20;
                else
                    fieldObj->flags &= ~0x20;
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
                    fieldObj->drawFlags |= 1;
                else
                    fieldObj->drawFlags &= ~1;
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
            if (fieldObj && strcmp(fieldObj->name, D_089BDA84) != 0)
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
            if (fieldObj && strcmp(fieldObj->name, D_089BDA84) != 0)
                FieldObj_StartRestoreColor(fieldObj, 0);
        }
    }
}

void FieldObj_SetSwitch(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if ((strcmp(fieldObj->name, ((char *)D_089BDA90)) == 0 || strcmp(fieldObj->name, D_089BDA98) == 0 ||
                    strcmp(fieldObj->name, D_089BDAA4) == 0 || strcmp(fieldObj->name, D_089BDAB0) == 0) &&
                id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= 0x20;
                    Flag_SetSwitch(fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~0x20;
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
            if (!(obj->flags & 0x8000) && (!(obj->flags & 0x100000) || !g_GameState.pauseMode) &&
                !(obj->flags & 0x10000)) {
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
            if ((obj->flags & 0x8000) && (!(obj->flags & 0x100000) || !g_GameState.pauseMode) &&
                !(obj->flags & 0x10000)) {
                if (!FieldObj_Update(obj))
                    FieldObj_Delete(obj);
            }
        }
    }
}

struct ANode {
    struct Actor *a;
    struct ANode *next;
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
            if (actor->stateFlags & 0x4000)
                continue;
            if (!(actor->flags & 0x1000) && actor->fadeStep == 5)
                continue;
            for (j = 0; j < 4; j++) {
                FieldObjNode *node;
                if (i == j)
                    continue;
                for (node = ((FieldObjNode *)(((char **)g_FieldObjLists)[j] + 0x230))->next;
                    node != (FieldObjNode *)(((char **)g_FieldObjLists)[j] + 0x230); node = node->next) {
                    FieldObj *fieldObj = node->obj;
                    if (fieldObj->flags & 0x10200)
                        continue;
                    if (fieldObj->flags & 0x80000000) {
                        if (actor->kind)
                            continue;
                    } else if (Event_IsActive())
                        continue;
                    if ((fieldObj->flags & 0x400000) && !(actor->flags & 0x4000))
                        continue;
                    if (!(fieldObj->flags & 0x140))
                        continue;
                    if (!FieldObj_IsActorInside(fieldObj, actor))
                        continue;
                    if (!actor->group)
                        fieldObj->flags |= 0x400;
                    else
                        fieldObj->flags |= 0x800;
                    if (fieldObj->flags & 0x40)
                        fieldObj->flags |= 0x80;
                    if (fieldObj->flags & 0x100)
                        FieldObj_HitActor(fieldObj, actor);
                }
            }
        }
    }
}

struct Node {
    FieldObj *val;
    Node *next;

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
    if (Field_HasFlag(0x10000000) != 0) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        for (Node *it1 = ((FieldList **)g_FieldObjLists)[i]->list.begin();
            it1 != ((FieldList **)g_FieldObjLists)[i]->list.end(); it1 = it1->next) {
            FieldObj *s3 = it1->val;
            if ((s3->flags & 0x410200) || !(s3->flags & 0x100)) {
                continue;
            }
            for (int j = 0; j < 4; j++) {
                if (i == j) {
                    continue;
                }
                for (Node *it2 = ((FieldList **)g_FieldObjLists)[j]->list.begin();
                    it2 != ((FieldList **)g_FieldObjLists)[j]->list.end(); it2 = it2->next) {
                    FieldObj *s1 = it2->val;
                    if ((s1->flags & 0x410200) || !(s1->flags & 0x100)) {
                        continue;
                    }
                    if (FieldObj_IsTouching(s3, s1)) {
                        Effect *s0 = EffectSystem_Create(0x1008000, 1);
                        if (s0) {
                            Vec3A p, s, d;
                            CollidePairsSub(d, (*(Vec3A *)&s1->position), (*(Vec3A *)&s3->position));
                            CollidePairsScale(s, d, 0.5f);
                            CollidePairsAdd(p, (*(Vec3A *)&s3->position), s);
                            Vec3 pos = *(Vec3 *)&p;
                            Vec3 *ppos = &pos;
                            pos.y -= 0.75f;
                            Vec3 rot;
                            Vec3 *prot = &rot;
                            rot.x = 0.0f;
                            rot.y = s3->rotation.y;
                            rot.z = 0.0f;
                            s0->position = pos;
                            s0->rotation = rot;
                        }
                        bool b = false;
                        Sound_PlaySeIndex((Sound *)g_Sound, 0x60, b, 0, 0x7F, 0x40);
                        s3->flags |= 0x200;
                        s1->flags |= 0x200;
                    }
                }
            }
        }
    }
}

void FieldObj_DrawFirst(void)
{
    int i, j, k;
    if (Field_HasFlag(0x1100)) {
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
        struct FieldObjNode *head = (struct FieldObjNode *)(((char **)g_FieldObjLists)[j] + 0x230);
        struct FieldObjNode *node;
        for (node = head->next; node != (struct FieldObjNode *)(((char **)g_FieldObjLists)[j] + 0x230);
            node = node->next) {
            struct FieldObj *fieldObj = node->obj;
            if ((fieldObj->flags & 0x10000) == 0) {
                if ((fieldObj->drawFlags & 1) == 0 && (fieldObj->drawFlags & 4) != 0) {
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
    if (Field_HasFlag(0x1100)) {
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
        struct FieldObjNode *head = (struct FieldObjNode *)(((char **)g_FieldObjLists)[j] + 0x230);
        struct FieldObjNode *node;
        for (node = head->next; node != (struct FieldObjNode *)(((char **)g_FieldObjLists)[j] + 0x230);
            node = node->next) {
            struct FieldObj *fieldObj = node->obj;
            if ((fieldObj->flags & 0x10000) == 0) {
                if ((fieldObj->drawFlags & 1) == 0 && (fieldObj->drawFlags & 4) == 0 &&
                    (fieldObj->drawFlags & 8) == 0) {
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

void FieldObj_LoadScript(const char *path, int i)
{
    Script *script = &g_FieldObjScripts[i];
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
            int *p = (int *)(((char *)script->base) + ((Sub80 *)script->file)->namesOffset);
            for (j = 0; *p; j++) {
                if (strcmp(((char *)script->base) + *p, name) == 0) {
                    if (outSlot)
                        *outSlot = i;
                    if (outIndex)
                        *outIndex = j;
                    return 1;
                }
                p++;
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

int FieldObj_RayCast(Pos3W *a, Pos3W *b, Pos3W *c, Pos3W *d)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (fieldObj && !(fieldObj->flags & 0x10008) && fieldObj->collisionData && fieldObj->collision &&
                Collision_RayCast(fieldObj->collision, (Vec3WA *)a, (Vec3WA *)b, 4, (Vec4A *)c, (Vec3WA *)d, 0))
                return 1;
        }
    }
    return 0;
}

int FieldObj_IsReliefId(int id)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (id == fieldObj->id && strstr(fieldObj->name, D_089BDABC))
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
                if (strstr(fieldObj->name, D_089BDAC4) || strstr(fieldObj->name, D_089BDAD0))
                    return 1;
            }
        }
    }
    return 0;
}

int FieldObj_IsEnabledId(int id)
{
    FieldObjList **area;
    int i;
    for (i = 0, area = g_FieldObjLists; i < 4; ++i, ++area) {
        FieldObjNode *head = &(*area)->head;
        FieldObjNode *node;
        for (node = head->next; node != head; node = node->next) {
            FieldObj *item = node->obj;
            if (id == item->id && !(item->flags & 0x10000))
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
    if (fieldObj && (strcmp(fieldObj->name, D_089BDB14) == 0 || strcmp(fieldObj->name, D_089BDB1C) == 0))
        return 1;
    return 0;
}

int FieldObj_IsRareTreasure(FieldObj *fieldObj)
{
    if (fieldObj && (strcmp(fieldObj->name, D_089BDB28) == 0 || strcmp(fieldObj->name, D_089BDB38) == 0))
        return 1;
    return 0;
}

int FieldObj_IsTrap(FieldObj *fieldObj)
{
    if (fieldObj) {
        const char *k = D_08A2964C;
        if (strncmp(fieldObj->name, k, strlen(k)) == 0)
            return 1;
    }
    return 0;
}

int FieldObj_IsStairs(FieldObj *fieldObj)
{
    if (!fieldObj)
        return 0;
    if (strcmp(fieldObj->name, D_089BDB54) != 0)
        return 0;
    return 1;
}

int FieldObj_IsCheckpoint(FieldObj *fieldObj)
{
    if (!fieldObj)
        return 0;
    if (strcmp(fieldObj->name, D_089BDA78) != 0)
        return 0;
    return 1;
}

int FieldObj_IsDoor(FieldObj *fieldObj)
{
    const char *first, *second, *name;
    if (fieldObj && ((first = D_08A29650, name = fieldObj->name, strncmp(name, first, strlen(first)) == 0) ||
                        (second = D_08A29654, strncmp(name, second, strlen(second)) == 0)))
        return 1;
    return 0;
}

int FieldObj_IsRecovery(FieldObj *fieldObj)
{
    if (!fieldObj)
        return 0;
    if (strcmp(fieldObj->name, D_089BDB74) != 0)
        return 0;
    return 1;
}

int FieldObj_IsSwitch(FieldObj *fieldObj)
{
    if (fieldObj && strncmp(fieldObj->name, D_089BDA90, strlen(D_089BDA90)) == 0)
        return 1;
    return 0;
}

int FieldObj_IsEnemyFlagObj(FieldObj *fieldObj)
{
    if (fieldObj) {
        const char *k = D_08A29658;
        if (strncmp(fieldObj->name2, k, strlen(k)) == 0)
            return 1;
    }
    return 0;
}

int FieldObj_IsWall(FieldObj *fieldObj)
{
    const char *first, *second, *third, *name;
    if (fieldObj && ((first = D_08A2965C, name = fieldObj->name, strncmp(name, first, strlen(first)) == 0) ||
                        (second = D_08A29660, strncmp(name, second, strlen(second)) == 0) ||
                        (third = D_08A29664, strncmp(name, third, strlen(third)) == 0) ||
                        strcmp(name, D_089BDAC4) == 0 || strcmp(name, D_089BDAD0) == 0))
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

int FieldObj_IsEnemyFlag(FieldObj *fieldObj)
{
    if (!FieldObj_IsEnemyFlagObj(fieldObj))
        return -1;
    return atoi(fieldObj->name2 + strlen(D_089BDB7C));
}

void FieldObj_Delete(FieldObj *fieldObj)
{
    g_ScriptContext.object = fieldObj;
    Script_Run((Script *)fieldObj);
    if (!(fieldObj->flags & 2)) {
        DList_Remove(&fieldObj->node);
    }
    FixedPool_Return((char *)g_FieldObjPool, (FileTask *)fieldObj);
}

struct Sub168 {
    char pad[0x40];
    struct Mat44A mat;
};

int FieldObj_Update(FieldObj *fieldObj)
{
    int res;
    if ((fieldObj->flags & 0x10) && !(g_GameState.flags & GAME_FIELD_ACTIVE)) {
        return 1;
    }
    g_ScriptContext.object = fieldObj;
    g_ScriptContext.actor = fieldObj->actor;
    res = Script_Update((Script *)fieldObj, 0);
    if (fieldObj->attachActorId >= 0) {
        Actor *actor = Actor_FindById(fieldObj->attachActorId);
        if (actor) {
            struct Mat44A mat;
            if (Actor_GetBoneMatrix(actor, fieldObj->attachBone, &mat)) {
                struct Sub168 *sub = (Sub168 *)fieldObj->model;
                if (sub) {
                    struct Vec4A sc;
                    struct Mat44A m2;
                    struct Vec4A *psc = &sc;
                    sc.x = 10.0f;
                    sc.y = 10.0f;
                    sc.z = 10.0f;
                    sc.w = 10.0f;
                    Vfpu_Mat4Identity(&m2);
                    m2.m[0][0] = sc.x;
                    m2.m[1][1] = sc.y;
                    m2.m[2][2] = sc.z;
                    Vfpu_Mat4Mul(&mat, &mat, &m2);
                    sub->mat = mat;
                }
            }
        }
    }
    return res;
}

void FieldObj_UpdateFade(FieldObj *fieldObj)
{
    float lo, step, v;
    struct Model *model;
    if (fieldObj->fadeFrames <= 0 || fieldObj->fadeFrame >= fieldObj->fadeFrames)
        return;
    lo = fieldObj->alphaFrom;
    step = (fieldObj->alphaTo - lo) / (float)fieldObj->fadeFrames;
    fieldObj->fadeFrame++;
    fieldObj->alpha = lo + step * (float)fieldObj->fadeFrame;
    if (!((struct Model **)fieldObj->vars))
        return;
    model = *((struct Model **)fieldObj->vars);
    if (!model)
        return;
    v = fieldObj->alpha * 255.0f;
    model->flags |= 0x40;
    model->alpha = (int)v;
}

struct UpdateMoveM {
    char p[0x10];
    float x, y, z;
};

struct R1 {
    struct UpdateMoveM *m;
};

static inline void SetPos(struct UpdateMoveM *m, struct Vec3WA *v)
{
    if (v) {
        m->x = v->x;
        m->y = v->y;
        m->z = v->z;
    }
    Model_BuildMatrix((Model *)m);
}

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

void FieldObj_UpdateMove(FieldObj *fieldObj)
{
    if (fieldObj->moveDuration) {
        if (fieldObj->moveTime != fieldObj->moveDuration) {
            struct Vec3WA v;
            v.x = fieldObj->moveFrom.x +
                  (fieldObj->moveTo.x - fieldObj->moveFrom.x) / fieldObj->moveDuration * fieldObj->moveTime;
            v.y = fieldObj->moveFrom.y +
                  (fieldObj->moveTo.y - fieldObj->moveFrom.y) / fieldObj->moveDuration * fieldObj->moveTime;
            v.z = fieldObj->moveFrom.z +
                  (fieldObj->moveTo.z - fieldObj->moveFrom.z) / fieldObj->moveDuration * fieldObj->moveTime;
            fieldObj->position = v;
            if (((struct R1 *)fieldObj->vars) && ((struct R1 *)fieldObj->vars)->m) {
                struct Vec3WA *position = &fieldObj->position;
                SetPos(((struct R1 *)fieldObj->vars)->m, position);
            };
        }
        fieldObj->moveTime++;
        fieldObj->moveTime = Clamp(fieldObj->moveDuration, 0, fieldObj->moveTime);
    }
}

void FieldObj_StartMove(FieldObj *fieldObj, Vec3W *v, int x)
{
    (*(Vec3W *)&fieldObj->moveFrom) = (*(Vec3W *)&fieldObj->position);
    (*(Vec3W *)&fieldObj->moveTo) = *v;
    fieldObj->moveTime = 0;
    fieldObj->moveDuration = x;
}

struct FU {
    unsigned f;
    char pad[0x1DC];
    int v;
};

struct FT {
    struct FU *u;
};

void FieldObj_SetModelColor(FieldObj *fieldObj, int v)
{
    struct FT *t = ((struct FT *)fieldObj->vars);
    if (t) {
        struct FU *u = t->u;
        if (u) {
            u->v = v;
            u->f |= 0x80;
        }
    }
}

void FieldObj_StartDarken(FieldObj *fieldObj, int a)
{
    if (((struct Model **)fieldObj->vars) && *((struct Model **)fieldObj->vars)) {
        struct Model *model = *((struct Model **)fieldObj->vars);
        if (!a) {
            FieldObj_SetModelColor(fieldObj, D_08A29648);
            return;
        }
        fieldObj->colorTime = 0;
        fieldObj->colorDuration = a;
        fieldObj->colorFrom = model->color;
        fieldObj->colorTo = D_08A29648;
    }
}

void FieldObj_StartRestoreColor(FieldObj *fieldObj, int a)
{
    if (((struct Model **)fieldObj->vars) && *((struct Model **)fieldObj->vars)) {
        struct Model *model = *((struct Model **)fieldObj->vars);
        if (!a) {
            FieldObj_SetModelColor(fieldObj, fieldObj->originalColor);
            return;
        }
        fieldObj->colorTime = 0;
        fieldObj->colorDuration = a;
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
    S *s = ((S *)fieldObj->shape);
    S *t;
    if (s == 0)
        return 0;
    t = ((S *)fieldObj2->shape);
    if (t == 0)
        return 0;
    switch (s->type) {
    case 0:
    case 1:
        break;
    case 2:
        if (Sphere_Overlaps((const Vec3Copy *)((float *)&fieldObj->position),
                (const Vec3Copy *)((float *)&fieldObj2->position), s->r, t->r))
            return 1;
        break;
    case 3:
        break;
    }
    return 0;
}

void FieldObj_Draw(FieldObj *fieldObj)
{
    int temp_a0;
    int temp_a0_2;
    int var_s1;
    int var_s2;

    (*(void **)((char *)(&g_ScriptContext) + 0x18)) = fieldObj;
    (*(int *)((char *)(&g_ScriptContext) + 0xC)) = (int)(*(int *)((char *)fieldObj + 0x1B8));
    temp_a0 = (*(int *)((char *)fieldObj + 0x10));
    if (temp_a0 != 0) {
        Script_RunAt((Script *)fieldObj, (int *)temp_a0);
    }
    var_s2 = 0;
    var_s1 = 0;
    if (var_s2 < (*(int *)((char *)fieldObj + 0x78))) {
        do {
            temp_a0_2 = (*(int *)((char *)(((*(int *)((char *)fieldObj + 0x7C)) + var_s1)) + 0x10));
            if (temp_a0_2 != 0) {
                Script_RunAt((Script *)fieldObj, (int *)temp_a0_2);
            }
            var_s2 += 1;
            var_s1 += 0xE0;
        } while (var_s2 < (*(int *)((char *)fieldObj + 0x78)));
    }
}

void FieldObj_SetTakenFlag(FieldObj *fieldObj)
{
    int new_var;
    new_var = -1;
    if (fieldObj->id == new_var) {
        return;
    }
    Flag_SetObjTaken(fieldObj->id, new_var);
}

void FieldObj_IsBarrier(FieldObj *fieldObj)
{
    if (!(fieldObj->name[0] == 0)) {
        int r0 = (int)strstr((const char *)(&D_089BDAD0), ((char *)fieldObj + 288));
        if (!(r0 != 0)) {
            int r1 = (int)strstr((const char *)(&D_089BDB98), ((char *)fieldObj + 288));
            if (!(r1 != 0)) {
                fieldObj->drawFlags = (fieldObj->drawFlags | 0x4);
            }
        }
    }
}

void FieldObj_DestroyScripts(void)
{
    __vec_delete((&g_FieldObjScripts), 0x20, 0xE0, (&Script_Dtor), 0, 0);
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
    if (Field_HasFlag(0x10000000))
        return;
    if ((*(int *)&actor->flags) & 0x100)
        return;
    for (int k = 0; k < 4; k++) {
        for (DListNode *nd = (*(List *)&g_FieldObjLists[k]->head).Begin();
            nd != (*(List *)&g_FieldObjLists[k]->head).End(); nd = nd->next) {
            FieldObj *fieldObj = (FieldObj *)nd->data;
            if (!fieldObj)
                continue;
            if ((*(int *)&fieldObj->flags) & 0x10008)
                continue;
            if (!fieldObj->collisionData)
                continue;
            if (!fieldObj->collision)
                continue;
            Vec3A from, to, n;
            Vec4A hit;
            int count;
            float yaw = sceVfpuScalarAtan2(actor->forward.x, actor->forward.z);
            from.x = actor->pos.x;
            from.y = actor->pos.y + 100.0f;
            from.z = actor->pos.z;
            Set(to, actor->pos.x, actor->pos.y - 100.0f, actor->pos.z);
            actor->stateFlags &= ~0x100;
            int moved = 0;
            if ((actor->options & 0x40) || (actor->stateFlags & 0x1000000)) {
                from.x = actor->pos.x;
                from.y = actor->prevPosition.y;
                from.z = actor->pos.z;
                to = (*(Vec3A *)&actor->prevPosition);
                from.y += 0.5f;
                to.y += 0.5f;
                if (Collision_RayCast(fieldObj->collision, (Vec3WA *)&from, (Vec3WA *)&to, 2, &hit, (Vec3WA *)&n, 0)) {
                    actor->pos.x = hit.x + n.x * actor->settings->width;
                    actor->pos.z = hit.z + n.z * actor->settings->width;
                    from.x = actor->pos.x;
                    from.y = actor->pos.y + 100.0f;
                    from.z = actor->pos.z;
                    Set(to, actor->pos.x, actor->pos.y - 100.0f, actor->pos.z);
                    actor->onGround = CollisionData_RayCast(
                        fieldObj->collisionData, &from, &to, 1, 1, &hit, &actor->groundNormal, &actor->groundAttr, 0);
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
                if (Collision_SphereCast(fieldObj->collision, (Vec3WA *)&from, 2, 1, &hit, (Vec3WA *)&n, (int)&count,
                        actor->settings->width)) {
                    n *= hit.w;
                    from.x += n.x;
                    from.z += n.z;
                    moved = 1;
                    actor->stateFlags |= 0x100;
                }
                if (count < 2)
                    break;
            }
            if (moved) {
                Vec4A q;
                q.x = from.x;
                q.y = actor->pos.y;
                q.z = from.z;
                q.w = 1.0f;
                Mat m;
                Vfpu_Mat4Identity(&m);
                sceVfpuMatrix4RotY(&m, &m, yaw);
                Vfpu_Mat4Translate(&m, &m, &q);
                memcpy(((Mat *)&actor->right), &m, 0x40);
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
    int id, n;
    int *p;
    if (mdl && !Field_HasFlag(0x100)) {
        Vfpu_Mat4Identity(&m);
        switch (fieldObj->kind) {
        case 0x17:
            id = 0x222600B;
            Model_GetBoneWorldMatrix((Model *)mdl, (void *)4, &m);
            p = ids;
            n = 3;
            break;
        case 0x18:
            id = 0x222600C;
            Model_GetBoneWorldMatrix((Model *)mdl, (void *)9, &m);
            p = one;
            n = 1;
            break;
        default:
            return;
        }
        switch (fieldObj->state) {
        case 0:
            if (m.m[3][1] - fieldObj->position.y > 0.0f) {
                fieldObj->state = 1;
                if (fieldObj->kind == 0x18) {
                    for (int i = 0; i < n; i++) {
                        Effect *effect = EffectSystem_Create(id, 1);
                        if (effect) {
                            Model_GetBoneWorldMatrix((Model *)mdl, (void *)p[i], &m);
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
                for (int i = 0; i < n; i++) {
                    Effect *effect = EffectSystem_Create(id, 1);
                    if (effect) {
                        Model_GetBoneWorldMatrix((Model *)mdl, (void *)p[i], &m);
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
    FieldObj *fieldObj = (FieldObj *)FixedPool_Take((void *)g_FieldObjPool);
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
        Model **vars = (Model **)(subs + 2);
        fieldObj->varCount = 8;
        fieldObj->vars = vars;
        Script_PrepareSub((Script *)fieldObj, (int)((void **)(fieldObj->scriptBase + 0xC))[kind]);
        if (!(flags & 2)) {
            fieldObj->node.data = fieldObj;
            DList_InsertBefore((DListNode *)&list->head, &fieldObj->node);
        }
    }
    return fieldObj;
}

void FieldObj_HitActor(FieldObj *fieldObj, Actor *actor)
{
    int st = 0, fl = 0;
    if (((int)actor->flags) & 0x10000)
        return;
    if (Actor_HasHitId(actor, fieldObj->serial))
        return;
    if (actor->kind && !CharaId_IsEnemy(actor->id))
        return;
    if (strstr(actor->name, D_089BDBCC))
        return;
    if ((fieldObj->flags & 0x400000) && actor->group)
        return;
    if (!(fieldObj->flags & 0x4000000)) {
        if (!Actor_IsTargetable(actor, 1))
            return;
        if (actor->id == 0x72)
            return;
    }
    if (fieldObj->effectKind != -1) {
        int d = Actor_ApplyHpMpEffect(actor, fieldObj->effectKind, fieldObj->effectAmount, fieldObj->effectParam);
        DungeonDamage_Show(&actor->position, d, -1, 0, 0);
        if ((((int)actor->flags) & 0x4000) && actor->partner) {
            d = Actor_ApplyHpMpEffect(
                actor->partner, fieldObj->effectKind, fieldObj->effectAmount, fieldObj->effectParam);
            DungeonDamage_Show(&actor->partner->position, d, -1, 0, 0);
        }
    }
    switch (fieldObj->effectKind) {
    case -1:
        if (fieldObj->actor) {
            if (!Actor_RollPartnerGuard(actor)) {
                if (!actor->kind) {
                    Chara_AddMpRatio(actor, -0.13f);
                    DungeonDamage_Show(&actor->position, (int)(Chara_GetMaxMp(actor) * -0.13f), -1, 0, 0);
                    if (actor->partner) {
                        Chara_AddHpRatio(actor->partner, -0.13f);
                        DungeonDamage_Show(
                            &actor->partner->position, (int)(Chara_GetMaxHp(actor->partner) * -0.13f), -1, 0, 0);
                        Chara_AddMpRatio(actor->partner, -0.13f);
                    }
                }
                FieldTrap_ShowBlast(actor);
                st = 9;
                fl = 0x20;
            } else {
                Actor_SwapWithPartner(((char *)&fieldObj->position), ((char *)&fieldObj->actor->position), actor);
                FieldTrap_ShowHit(actor);
                fl = 0x8000;
            }
            ActorMgr_RequestHidden(0, 0xF, 0);
        }
        break;
    case 0x1D:
        st = 1;
        fl = 0x20;
        switch (fieldObj->hitKind) {
        case 0:
            st = 0x11;
            break;
        case 1:
            st = 0x21;
            break;
        }
        actor->autoBattleTimer -= 2;
        break;
    }
    if (fl) {
        if (!(fl & 0x8000)) {
            if (((int)actor->flags) & 0x14000) {
                actor->blinkTime = 0x96;
                if ((((int)actor->flags) & 0x4000) && actor->partner)
                    actor->partner->blinkTime = 0x96;
            }
            if (((int)actor->stateFlags) & 0x30000) {
                if (((int)actor->flags) & 0x10000) {
                    if (actor->leader)
                        actor->leader->aiEvents |= 0x200;
                } else {
                    actor->aiEvents |= 0x200;
                }
            }
        }
        if (fieldObj->flags & 0x400000) {
            GameCamera_StartShakeEx((int)g_Camera, 0.0f, 4, 0x1E, 1.25f, 0.75f, 0.75f, 100.0f, 100.0f);
        } else if (actor->kind) {
            Actor *p = Actor_FindByKind(0);
            if (p) {
                if (Chara_GetLevel(p) - Chara_GetLevel(actor) >= 5) {
                    if (!(*((int *)actor->settings) & 0x8000)) {
                        actor->flags |= 0x80;
                        Actor_SetAction(actor, 17, 0);
                    }
                    goto end;
                } else if (fieldObj->actor && !fieldObj->actor->group && (FieldStatus_GetFlags() & 0x80)) {
                    actor->safeTime = 0xE1;
                    st |= 0x40;
                    FieldTrap_SpawnStan(actor);
                } else {
                    actor->safeTime = 0x96;
                    FieldTrap_SpawnStan(actor);
                }
                if ((((int)actor->flags) & 0x4000) && actor->partner) {
                    actor->partner->safeTime = actor->safeTime;
                    FieldTrap_SpawnStan(actor->partner);
                }
            }
        }
    end:
        actor->stateFlags |= fl;
        actor->reactions = st;
        if ((((int)actor->flags) & 0x4000) && actor->partner) {
            actor->partner->stateFlags |= fl;
            actor->partner->reactions = st;
        }
        if ((((int)actor->flags) & 0x4000) && actor->partner && Chara_GetHp(actor->partner) <= 0)
            Chara_SetHp(actor->partner, 1);
    }
    if (fieldObj->flags & 0x4000000)
        actor->aiEvents |= 0x80;
    else if (fieldObj->flags & 0x400000)
        actor->aiEvents |= 0x40;
    fieldObj->flags |= 0x200;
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
