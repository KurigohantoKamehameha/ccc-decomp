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
int FieldObj_IsActorInside(FieldObj *, struct Actor *);
extern char D_089BDABC[1];
extern int D_089BDB14;
extern int D_089BDB1C;
extern int D_089BDB28;
extern int D_089BDB38;
extern const char *D_08A2964C;
extern char D_089BDB54[];
extern int D_08A29650;
extern int D_08A29654;
extern char D_089BDB74[];
extern const char *D_08A29658;
extern int D_08A2965C;
extern int D_08A29660;
extern int D_08A29664;
extern int D_089BDB7C;
extern int D_08A29648;
extern char D_089BDB98[];
extern int __vec_delete(void *, int, int, void *, int, int);
int CollisionData_RayCast(void *, Vec3A *, Vec3A *, int, int, Vec4A *, Vec3A *, int *, int);
extern const char D_089BDBCC[1];
void GameCamera_StartShakeEx(int, float, int, int, float, float, float, float, float);
void FieldTrap_SpawnStan(Actor *);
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
        FieldObjNode *n = head->next;
        while (n != head) {
            FieldObj *obj = n->obj;
            n = n->next;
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
    FieldObjNode *n;
    FieldObj *o;

    i = 0;
    w = (char **)g_FieldObjLists;
    do {
        n = ((FieldObjNode *)(*w + 0x230))->next;
        if (n != (FieldObjNode *)(*w + 0x230)) {
            do {
                o = n->obj;
                n = n->next;
                if (strcmp(o->name, name) == 0 && o->id == id)
                    return o;
            } while (n != (FieldObjNode *)(*w + 0x230));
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

void FieldObj_SetHidden(int a, int b, int hide)
{
    FieldObj *s = FieldObj_FindByName((const char *)a, b);
    if (!s)
        return;
    Obj *o = ((Obj *)s->model);
    if (!o)
        return;
    if (hide)
        o->flags.set(0, 0, 0, 0);
    else
        o->flags.set(1, 1, 1, 1);
}

FieldObj *FieldObj_FindByFlags(unsigned int mask, int id)
{
    int i;
    for (i = 0; i < 4; ++i) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *n = head->next;
        while (n != head) {
            FieldObj *obj = n->obj;
            n = n->next;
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
        struct FieldObjNode *h = HEAD(l);
        struct FieldObjNode *p = h->next;
        if (p != h) {
            do {
                struct FieldObj *o = p->obj;
                p = p->next;
                if (strcmp(o->name, name) == 0)
                    o->radius = v;
            } while (p != HEAD(l));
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
        FieldObjNode *h = &g_FieldObjLists[i]->head;
        for (FieldObjNode *it = h->next; it != &g_FieldObjLists[i]->head; it = it->next) {
            FieldObj *o = it->obj;
            if ((o->flags & mask) && !(o->flags & excl)) {
                float len;
                int t = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), pos, &o->position);
                if (t == -1 || t < 4) {
                    Sub(n, *pos, o->position);
                    d = n;
                    len = Length(d);
                } else {
                    len = (float)(t * 4);
                }
                if (len < best) {
                    best = len;
                    ret = o;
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
        struct FieldObjNode *h = HEAD(l);
        struct FieldObjNode *p = h->next;
        if (p != h) {
            do {
                int f = p->obj->flags;
                if ((f & m1) && !(f & m2))
                    n++;
                p = p->next;
            } while (p != h);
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
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if (strcmp(o->name, name) == 0 && id == o->id) {
                if (on == 1)
                    o->flags |= 0x10000;
                else
                    o->flags &= ~0x10000;
                FieldObj_Update(o);
                return;
            }
        }
    }
}

void FieldObj_SetDoor(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *n;
        for (n = ((FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230))->next;
            n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if ((strcmp(o->name, D_089BD998) == 0 || strcmp(o->name, D_089BD9A0) == 0 ||
                    strcmp(o->name, D_089BD9B0) == 0 || strcmp(o->name, D_089BD9C0) == 0 ||
                    strcmp(o->name, D_089BD9D0) == 0) &&
                id == o->id) {
                if (on) {
                    Actor *a = Actor_FindByKind(1);
                    if (a)
                        a->aiEvents |= 0x2000;
                    o->flags |= 0x20;
                    Flag_SetDoor(o->id, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetDoor(o->id, 0);
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        FieldObjNode *n;
        for (n = ((FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230))->next;
            n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if ((strcmp(o->name, D_089BD9E0) == 0 || strcmp(o->name, D_089BD9E8) == 0 ||
                    strcmp(o->name, D_089BD9F8) == 0 || strcmp(o->name, D_089BDA08) == 0 ||
                    strcmp(o->name, D_089BDA18) == 0) &&
                id == o->id) {
                if (on)
                    o->flags |= 0x20;
                else
                    o->flags &= ~0x20;
            }
        }
    }
}

void FieldObj_ToggleShieldLv1(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if (strcmp(o->name, D_089BDA34) == 0 && id == o->id) {
                if (on) {
                    o->flags |= 0x20;
                    Flag_SetShieldLv1(o->id, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetShieldLv1(o->id, 0);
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
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if (strcmp(o->name, D_089BDA40) == 0 && id == o->id) {
                if (on) {
                    o->flags |= 0x20;
                    Flag_SetShieldLv2(o->id, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetShieldLv2(o->id, 0);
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
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if (strcmp(o->name, D_089BDA4C) == 0 && id == o->id) {
                if (on) {
                    o->flags |= 0x20;
                    Flag_SetShieldLv3(o->id, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetShieldLv3(o->id, 0);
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
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if (strcmp(o->name, D_089BDA58) == 0 && id == o->id) {
                if (on) {
                    o->flags |= 0x20;
                    Flag_SetShield(o->id, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetShield(o->id, 0);
                }
            }
        }
    }
}

void FieldObj_ToggleRaniDoor(int id, int on)
{
    FieldObjNode *n = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        for (n = n->next; n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); n = n->next) {
            o = n->obj;
            if (strcmp(o->name, D_089BDA60) == 0 && id == o->id) {
                if (on) {
                    o->flags |= 0x20;
                    Flag_SetFloorObject(id, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetFloorObject(id, 0);
                }
            }
        }
    }
}

void FieldObj_ToggleJinakoDoor(int n0, int zz22)
{
    FieldObjNode *head = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        for (head = head->next; head != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); head = head->next) {
            o = head->obj;
            if (strcmp(o->name, D_089BDA6C) == 0 && n0 == o->id) {
                if (zz22) {
                    o->flags |= 0x20;
                    Flag_SetJinakoDoor(n0, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetJinakoDoor(n0, 0);
                }
            }
        }
    }
}

void FieldObj_SetCheckpointActive(int id, int on)
{
    FieldObjNode *n = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        for (n = n->next; n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); n = n->next) {
            o = n->obj;
            if (strcmp(o->name, ((char *)D_089BDA78)) == 0) {
                if (on)
                    o->flags |= 0x20;
                else
                    o->flags &= ~0x20;
            }
        }
    }
}

void FieldObj_SetHiddenById(int id, int on)
{
    FieldObjNode *n = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = &g_FieldObjLists[i]->head;
        for (n = n->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            o = n->obj;
            if (o && id == o->id) {
                if (on)
                    o->drawFlags |= 1;
                else
                    o->drawFlags &= ~1;
            }
        }
    }
}

void FieldObj_DarkenAll(void)
{
    FieldObjNode *n = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = &g_FieldObjLists[i]->head;
        for (n = n->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            o = n->obj;
            if (o && strcmp(o->name, D_089BDA84) != 0)
                FieldObj_StartDarken(o, 0);
        }
    }
}

void FieldObj_RestoreColorAll(void)
{
    FieldObjNode *n = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = &g_FieldObjLists[i]->head;
        for (n = n->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            o = n->obj;
            if (o && strcmp(o->name, D_089BDA84) != 0)
                FieldObj_StartRestoreColor(o, 0);
        }
    }
}

void FieldObj_SetSwitch(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if ((strcmp(o->name, ((char *)D_089BDA90)) == 0 || strcmp(o->name, D_089BDA98) == 0 ||
                    strcmp(o->name, D_089BDAA4) == 0 || strcmp(o->name, D_089BDAB0) == 0) &&
                id == o->id) {
                if (on) {
                    o->flags |= 0x20;
                    Flag_SetSwitch(o->id, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetSwitch(o->id, 0);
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
        struct ANode *h = &g_ActorMgr.l[i].head;
        struct ANode *an;
        for (an = h->next; an != h; an = an->next) {
            struct Actor *a = an->a;
            if (a->stateFlags & 0x4000)
                continue;
            if (!(a->flags & 0x1000) && a->fadeStep == 5)
                continue;
            for (j = 0; j < 4; j++) {
                FieldObjNode *n;
                if (i == j)
                    continue;
                for (n = ((FieldObjNode *)(((char **)g_FieldObjLists)[j] + 0x230))->next;
                    n != (FieldObjNode *)(((char **)g_FieldObjLists)[j] + 0x230); n = n->next) {
                    FieldObj *o = n->obj;
                    if (o->flags & 0x10200)
                        continue;
                    if (o->flags & 0x80000000) {
                        if (a->kind)
                            continue;
                    } else if (Event_IsActive())
                        continue;
                    if ((o->flags & 0x400000) && !(a->flags & 0x4000))
                        continue;
                    if (!(o->flags & 0x140))
                        continue;
                    if (!FieldObj_IsActorInside(o, a))
                        continue;
                    if (!a->group)
                        o->flags |= 0x400;
                    else
                        o->flags |= 0x800;
                    if (o->flags & 0x40)
                        o->flags |= 0x80;
                    if (o->flags & 0x100)
                        FieldObj_HitActor(o, a);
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
        Script *s = &g_FieldObjScripts[i];
        if (s->file) {
            g_FieldObjScripts[i].regs[0] = 0;
            Script_RunAt(&g_FieldObjScripts[i], g_FieldObjScripts[i].frameCode);
        }
    }
    for (j = 0; j < 4; j++) {
        struct FieldObjNode *head = (struct FieldObjNode *)(((char **)g_FieldObjLists)[j] + 0x230);
        struct FieldObjNode *n;
        for (n = head->next; n != (struct FieldObjNode *)(((char **)g_FieldObjLists)[j] + 0x230); n = n->next) {
            struct FieldObj *o = n->obj;
            if ((o->flags & 0x10000) == 0) {
                if ((o->drawFlags & 1) == 0 && (o->drawFlags & 4) != 0) {
                    FieldObj_Draw(o);
                }
            }
        }
    }
    for (k = 0; k < 0x20; k++) {
        Script *s = &g_FieldObjScripts[k];
        if (s->file) {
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
        Script *s = &g_FieldObjScripts[i];
        if (s->file) {
            g_FieldObjScripts[i].regs[0] = 0;
            Script_RunAt(&g_FieldObjScripts[i], g_FieldObjScripts[i].frameCode);
        }
    }
    for (j = 0; j < 4; j++) {
        struct FieldObjNode *head = (struct FieldObjNode *)(((char **)g_FieldObjLists)[j] + 0x230);
        struct FieldObjNode *n;
        for (n = head->next; n != (struct FieldObjNode *)(((char **)g_FieldObjLists)[j] + 0x230); n = n->next) {
            struct FieldObj *o = n->obj;
            if ((o->flags & 0x10000) == 0) {
                if ((o->drawFlags & 1) == 0 && (o->drawFlags & 4) == 0 && (o->drawFlags & 8) == 0) {
                    FieldObj_Draw(o);
                }
            }
        }
    }
    for (k = 0; k < 0x20; k++) {
        Script *s = &g_FieldObjScripts[k];
        if (s->file) {
            g_FieldObjScripts[k].regs[0] = 1;
            Script_RunAt(&g_FieldObjScripts[k], g_FieldObjScripts[k].frameCode);
        }
    }
}

void FieldObj_LoadScript(const char *path, int i)
{
    Script *s = &g_FieldObjScripts[i];
    if (!path) {
        if (!s->file)
            return;
        Script_PrepareSub(s, ((int *)s->base)[1]);
        Script_Update(s, 0);
        Script_Release(s);
    } else {
        Script_LoadFile(s, path);
        s->exitCode = 0;
        Script_PrepareSub(s, ((int *)s->base)[0]);
        Script_Update(s, 0);
    }
}

typedef struct Sub80 {
    char pad00[8];
    int namesOffset;
} Sub80;

int FieldObj_FindScriptEntry(int unused, const char *name, int *outSlot, int *outIndex)
{
    int i = 0;
    Script *s = &g_FieldObjScripts[i];
    do {
        if (((Sub80 *)s->file)) {
            int j;
            int *p = (int *)(((char *)s->base) + ((Sub80 *)s->file)->namesOffset);
            for (j = 0; *p; j++) {
                if (strcmp(((char *)s->base) + *p, name) == 0) {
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
        ++s;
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
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if (o && !(o->flags & 0x10008) && o->collisionData && o->collision &&
                Collision_RayCast((Collision *)o->collision, (Vec3WA *)a, (Vec3WA *)b, 4, (Vec4A *)c, (Vec3WA *)d, 0))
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
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if (id == o->id && strstr(o->name, D_089BDABC))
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
        FieldObjNode *n;
        for (n = head->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            FieldObj *o = n->obj;
            if (id == o->id) {
                if (strstr(o->name, D_089BDAC4) || strstr(o->name, D_089BDAD0))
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

void FieldObj_AttachToActor(int p0, int p1, int p2, int p3)
{
    FieldObj *r0 = FieldObj_FindByName((const char *)p0, p1);
    if (r0 == 0) {
        return;
    }
    r0->attachActorId = p2;
    r0->attachBone = p3;
    return;
}

void FieldObj_DetachFromActor(int *arg0, int arg1)
{
    FieldObj *r0 = FieldObj_FindByName((const char *)arg0, arg1);
    if (r0 == 0) {
        return;
    }
    r0->attachActorId = -1;
    r0->attachBone = -1;
    return;
}

int FieldObj_IsTreasure(int arg0)
{
    int temp_s0;

    if ((arg0 != 0) && ((temp_s0 = arg0 + 0x120, (strcmp((const char *)temp_s0, (const char *)&D_089BDB14) == 0)) ||
                           (strcmp((const char *)temp_s0, (const char *)&D_089BDB1C) == 0))) {
        return 1;
    }
    return 0;
}

int FieldObj_IsRareTreasure(int arg0)
{
    int temp_s0;

    if ((arg0 != 0) && ((temp_s0 = arg0 + 0x120, (strcmp((const char *)temp_s0, (const char *)&D_089BDB28) == 0)) ||
                           (strcmp((const char *)temp_s0, (const char *)&D_089BDB38) == 0))) {
        return 1;
    }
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

int FieldObj_IsStairs(int p0)
{
    if (p0 == 0) {
        return 0;
    }
    int r0 = strcmp((const char *)(p0 + 288), (const char *)(&D_089BDB54));
    if (r0 != 0) {
        return 0;
    }
    return 0x1;
}

int FieldObj_IsCheckpoint(int p0)
{
    if (p0 == 0) {
        return 0;
    }
    int r0 = strcmp((const char *)(p0 + 288), (const char *)(&D_089BDA78));
    if (r0 != 0) {
        return 0;
    }
    return 0x1;
}

int FieldObj_IsDoor(int arg0)
{
    int temp_s0;
    int temp_s1;
    int temp_s1_2;

    if ((arg0 != 0) &&
        ((temp_s1 = D_08A29650, temp_s0 = arg0 + 0x120,
             (strncmp((const char *)temp_s0, (const char *)temp_s1, strlen((const char *)temp_s1)) == 0)) ||
            (temp_s1_2 = D_08A29654,
                (strncmp((const char *)temp_s0, (const char *)temp_s1_2, strlen((const char *)temp_s1_2)) == 0)))) {
        return 1;
    }
    return 0;
}

int FieldObj_IsRecovery(int p0)
{
    if (p0 == 0) {
        return 0;
    }
    int r0 = strcmp((const char *)(p0 + 288), (const char *)(&D_089BDB74));
    if (r0 != 0) {
        return 0;
    }
    return 0x1;
}

int FieldObj_IsSwitch(int arg0)
{
    if ((arg0 != 0) &&
        (strncmp((const char *)(arg0 + 0x120), (const char *)&D_089BDA90, strlen((const char *)&D_089BDA90)) == 0)) {
        return 1;
    }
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

int FieldObj_IsWall(int arg0)
{
    int temp_s0;
    int temp_s1;
    int temp_s1_2;
    int temp_s1_3;

    if ((arg0 != 0) &&
        ((temp_s1 = D_08A2965C, temp_s0 = arg0 + 0x120,
             (strncmp((const char *)temp_s0, (const char *)temp_s1, strlen((const char *)temp_s1)) == 0)) ||
            (temp_s1_2 = D_08A29660,
                (strncmp((const char *)temp_s0, (const char *)temp_s1_2, strlen((const char *)temp_s1_2)) == 0)) ||
            (temp_s1_3 = D_08A29664,
                (strncmp((const char *)temp_s0, (const char *)temp_s1_3, strlen((const char *)temp_s1_3)) == 0)) ||
            (strcmp((const char *)temp_s0, (const char *)&D_089BDAC4) == 0) ||
            (strcmp((const char *)temp_s0, (const char *)&D_089BDAD0) == 0))) {
        return 1;
    }
    return 0;
}

int FieldObj_IsMinimapIcon(FieldObj *fieldObj)
{
    if ((FieldObj_IsTreasure((int)fieldObj) != 0) || (FieldObj_IsRareTreasure((int)fieldObj) != 0) ||
        (FieldObj_IsTrap(fieldObj) != 0) || (FieldObj_IsStairs((int)fieldObj) != 0) ||
        (FieldObj_IsCheckpoint((int)fieldObj) != 0) || (FieldObj_IsDoor((int)fieldObj) != 0) ||
        (FieldObj_IsRecovery((int)fieldObj) != 0) || (FieldObj_IsSwitch((int)fieldObj) != 0) ||
        (FieldObj_IsEnemyFlagObj(fieldObj) != 0) || (FieldObj_IsWall((int)fieldObj) != 0)) {
        return 1;
    }
    return 0;
}

int FieldObj_IsEnemyFlag(int arg0)
{
    if (FieldObj_IsEnemyFlagObj((FieldObj *)arg0) == 0) {
        return -1;
    }
    return atoi((const char *)(arg0 + strlen((const char *)&D_089BDB7C) + 0x140));
}

void FieldObj_Delete(FieldObj *fieldObj)
{
    (*(void **)((char *)(&g_ScriptContext) + 0x18)) = fieldObj;
    Script_Run((Script *)fieldObj);
    if (!((*(int *)((char *)fieldObj + 0xEC)) & 2)) {
        DList_Remove((DListNode *)(void *)((signed char *)fieldObj + 0x230));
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
    g_ScriptContext.actor = (Actor *)fieldObj->actor;
    res = Script_Update((Script *)fieldObj, 0);
    if (fieldObj->attachActorId >= 0) {
        Actor *p = Actor_FindById(fieldObj->attachActorId);
        if (p) {
            struct Mat44A mat;
            if (Actor_GetBoneMatrix(p, fieldObj->attachBone, &mat)) {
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
    struct Model *x;
    if (fieldObj->fadeFrames <= 0 || fieldObj->fadeFrame >= fieldObj->fadeFrames)
        return;
    lo = fieldObj->alphaFrom;
    step = (fieldObj->alphaTo - lo) / (float)fieldObj->fadeFrames;
    fieldObj->fadeFrame++;
    fieldObj->alpha = lo + step * (float)fieldObj->fadeFrame;
    if (!((struct Model **)fieldObj->vars))
        return;
    x = *((struct Model **)fieldObj->vars);
    if (!x)
        return;
    v = fieldObj->alpha * 255.0f;
    x->flags |= 0x40;
    x->alpha = (int)v;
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
                struct Vec3WA *q = &fieldObj->position;
                SetPos(((struct R1 *)fieldObj->vars)->m, q);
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
        struct Model *q = *((struct Model **)fieldObj->vars);
        if (!a) {
            FieldObj_SetModelColor(fieldObj, D_08A29648);
            return;
        }
        fieldObj->colorTime = 0;
        fieldObj->colorDuration = a;
        fieldObj->colorFrom = q->color;
        fieldObj->colorTo = D_08A29648;
    }
}

void FieldObj_StartRestoreColor(FieldObj *fieldObj, int a)
{
    if (((struct Model **)fieldObj->vars) && *((struct Model **)fieldObj->vars)) {
        struct Model *q = *((struct Model **)fieldObj->vars);
        if (!a) {
            FieldObj_SetModelColor(fieldObj, fieldObj->originalColor);
            return;
        }
        fieldObj->colorTime = 0;
        fieldObj->colorDuration = a;
        fieldObj->colorFrom = q->color;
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

extern void FieldObj_SetTakenFlag(FieldObj *fieldObj)
{
    int new_var;
    new_var = -1;
    if (fieldObj->id == new_var) {
        return;
    }
    Flag_SetObjTaken(fieldObj->id, new_var);
    return;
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
    return;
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

void FieldObj_CollideActor(Actor *a)
{
    if (Field_HasFlag(0x10000000))
        return;
    if ((*(int *)&a->flags) & 0x100)
        return;
    for (int k = 0; k < 4; k++) {
        for (DListNode *nd = (*(List *)&g_FieldObjLists[k]->head).Begin();
            nd != (*(List *)&g_FieldObjLists[k]->head).End(); nd = nd->next) {
            FieldObj *o = (FieldObj *)nd->data;
            if (!o)
                continue;
            if ((*(int *)&o->flags) & 0x10008)
                continue;
            if (!(*(void **)&o->collisionData))
                continue;
            if (!o->collision)
                continue;
            Vec3A from, to, n;
            Vec4A hit;
            int count;
            float yaw = sceVfpuScalarAtan2(a->forward.x, a->forward.z);
            from.x = a->pos.x;
            from.y = a->pos.y + 100.0f;
            from.z = a->pos.z;
            Set(to, a->pos.x, a->pos.y - 100.0f, a->pos.z);
            a->stateFlags &= ~0x100;
            int moved = 0;
            if ((a->options & 0x40) || (a->stateFlags & 0x1000000)) {
                from.x = a->pos.x;
                from.y = a->prevPosition.y;
                from.z = a->pos.z;
                to = (*(Vec3A *)&a->prevPosition);
                from.y += 0.5f;
                to.y += 0.5f;
                if (Collision_RayCast(
                        (Collision *)o->collision, (Vec3WA *)&from, (Vec3WA *)&to, 2, &hit, (Vec3WA *)&n, 0)) {
                    a->pos.x = hit.x + n.x * a->settings->width;
                    a->pos.z = hit.z + n.z * a->settings->width;
                    from.x = a->pos.x;
                    from.y = a->pos.y + 100.0f;
                    from.z = a->pos.z;
                    Set(to, a->pos.x, a->pos.y - 100.0f, a->pos.z);
                    a->onGround = CollisionData_RayCast(
                        (*(void **)&o->collisionData), &from, &to, 1, 1, &hit, &a->groundNormal, &a->groundAttr, 0);
                    if (a->onGround)
                        a->pos.y = hit.y;
                }
            }
            from.x = a->pos.x;
            from.y = a->pos.y + 0.6f;
            from.z = a->pos.z;
            for (int i = 0; i < 2; i++) {
                count = 0;
                hit.w = -99999.9f;
                if (Collision_SphereCast((Collision *)o->collision, (Vec3WA *)&from, 2, 1, &hit, (Vec3WA *)&n,
                        (int)&count, a->settings->width)) {
                    n *= hit.w;
                    from.x += n.x;
                    from.z += n.z;
                    moved = 1;
                    a->stateFlags |= 0x100;
                }
                if (count < 2)
                    break;
            }
            if (moved) {
                Vec4A q;
                q.x = from.x;
                q.y = a->pos.y;
                q.z = from.z;
                q.w = 1.0f;
                Mat m;
                Vfpu_Mat4Identity(&m);
                sceVfpuMatrix4RotY(&m, &m, yaw);
                Vfpu_Mat4Translate(&m, &m, &q);
                memcpy(((Mat *)&a->right), &m, 0x40);
                a->position.x = a->pos.x;
                a->position.y = a->pos.y;
                a->position.z = a->pos.z;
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
                        Effect *e = EffectSystem_Create(id, 1);
                        if (e) {
                            Model_GetBoneWorldMatrix((Model *)mdl, (void *)p[i], &m);
                            a.x = m.m[3][0];
                            a.y = fieldObj->position.y;
                            a.z = m.m[3][2];
                            e->position = a;
                        }
                    }
                }
            }
            break;
        case 1:
            if (m.m[3][1] - fieldObj->position.y < 0.0f) {
                fieldObj->state = 0;
                for (int i = 0; i < n; i++) {
                    Effect *e = EffectSystem_Create(id, 1);
                    if (e) {
                        Model_GetBoneWorldMatrix((Model *)mdl, (void *)p[i], &m);
                        b.x = m.m[3][0];
                        b.y = fieldObj->position.y;
                        b.z = m.m[3][2];
                        e->position = b;
                    }
                }
            }
            break;
        }
    }
}

struct Obj8E0 {
    int f00;
    int speed;
    int f08;
    int f0C;
    int f10;
    int frameCode;
    char pad18[0x2C];
    char *scriptBase;
    int varCount;
    void *vars;
    char pad50[0x28];
    int subScriptCount;
    struct Script *subScripts;
    char pad80[0x54];
    struct Obj8E0 *owner;
    int fD8;
    int fDC;
    int kind;
    int scriptId;
    int id;
    int flags;
    int drawFlags;
    int linkId;
    int serial;
    int fFC;
    int hitParams[8];
    char pad120[0x40];
    int attachActorId;
    int attachBone;
    int model;
    int f16C;
    struct Vec3W position;
    struct Vec3W scale;
    struct Vec3W rotation;
    int shape;
    float radius;
    float drawDistance;
    float alpha;
    float alphaFrom;
    float alphaTo;
    int actor;
    char pad1BC[0x14];
    int fadeFrame;
    int fadeFrames;
    int f1D8;
    int collisionData;
    int collision;
    char pad1E4[0x4C];
    struct Obj8E0 *listNext;
    char pad234[0xC];
};

Obj8E0 *FieldObj_New(Obj8E0 *a0, int a1, int a2, Vec3W *a3, Vec3W *t0, Vec3W *t1, int t2, int t3)
{
    struct Obj8E0 *o = (Obj8E0 *)FixedPool_Take((void *)g_FieldObjPool);
    struct Script *subs;
    int i;
    if (o) {
        memset(o, 0, sizeof(struct Obj8E0));
        o->flags = t2;
        o->drawFlags = 0;
        o->kind = a2;
        o->scriptId = a1;
        o->id = -1;
        o->linkId = -1;
        o->serial = GameState_NextSerial();
        o->model = t3;
        o->hitParams[0] = -1;
        o->hitParams[1] = -1;
        o->hitParams[2] = -1;
        o->hitParams[3] = -1;
        o->hitParams[4] = -1;
        o->hitParams[5] = -1;
        o->hitParams[6] = -1;
        o->hitParams[7] = -1;
        o->attachActorId = -1;
        o->attachBone = -1;
        o->position = *a3;
        o->scale = *t0;
        o->rotation = *t1;
        o->shape = 0;
        o->scriptBase = g_FieldObjScripts[a1].base;
        o->owner = o;
        o->frameCode = 0;
        o->f10 = 0;
        o->drawDistance = 25.0f;
        o->alpha = 1.0f;
        o->alphaFrom = 0.0f;
        o->alphaTo = 0.0f;
        o->radius = 0.5f;
        o->actor = 0;
        o->fadeFrame = 0;
        o->fadeFrames = 0;
        o->collisionData = 0;
        o->collision = 0;
        subs = (struct Script *)(o + 1);
        o->subScripts = subs;
        o->subScriptCount = 2;
        o->speed = 0x100;
        for (i = 0; i < o->subScriptCount; i++) {
            o->subScripts[i].pc = 0;
            o->subScripts[i].owner = (Script *)o;
            o->subScripts[i].base = o->scriptBase;
            o->subScripts[i].frameCode = 0;
            o->subScripts[i].f10 = 0;
            o->subScripts[i].speed = 0x100;
        }
        {
            void *p4c = subs + 2;
            o->varCount = 8;
            o->vars = p4c;
        }
        Script_PrepareSub((Script *)o, (int)((void **)(o->scriptBase + 0xC))[a2]);
        if (!(t2 & 2)) {
            o->listNext = o;
            DList_InsertBefore((DListNode *)&a0->listNext, (DListNode *)&o->listNext);
        }
    }
    return o;
}

void FieldObj_HitActor(FieldObj *fieldObj, Actor *a)
{
    int st = 0, fl = 0;
    if (((int)a->flags) & 0x10000)
        return;
    if (Actor_HasHitId(a, fieldObj->serial))
        return;
    if (a->kind && !CharaId_IsEnemy(a->id))
        return;
    if (strstr(a->name, D_089BDBCC))
        return;
    if ((fieldObj->flags & 0x400000) && a->group)
        return;
    if (!(fieldObj->flags & 0x4000000)) {
        if (!Actor_IsTargetable(a, 1))
            return;
        if (a->id == 0x72)
            return;
    }
    if (fieldObj->effectKind != -1) {
        int d = Actor_ApplyHpMpEffect(a, fieldObj->effectKind, fieldObj->effectAmount, fieldObj->effectParam);
        DungeonDamage_Show(&a->position, d, -1, 0, 0);
        if ((((int)a->flags) & 0x4000) && a->partner) {
            d = Actor_ApplyHpMpEffect(a->partner, fieldObj->effectKind, fieldObj->effectAmount, fieldObj->effectParam);
            DungeonDamage_Show(&a->partner->position, d, -1, 0, 0);
        }
    }
    switch (fieldObj->effectKind) {
    case -1:
        if (((Actor *)fieldObj->actor)) {
            if (!Actor_RollPartnerGuard(a)) {
                if (!a->kind) {
                    Chara_AddMpRatio(a, -0.13f);
                    DungeonDamage_Show(&a->position, (int)(Chara_GetMaxMp(a) * -0.13f), -1, 0, 0);
                    if (a->partner) {
                        Chara_AddHpRatio(a->partner, -0.13f);
                        DungeonDamage_Show(&a->partner->position, (int)(Chara_GetMaxHp(a->partner) * -0.13f), -1, 0, 0);
                        Chara_AddMpRatio(a->partner, -0.13f);
                    }
                }
                FieldTrap_ShowBlast(a);
                st = 9;
                fl = 0x20;
            } else {
                Actor_SwapWithPartner(
                    ((char *)&fieldObj->position), ((char *)&((Actor *)fieldObj->actor)->position), a);
                FieldTrap_ShowHit(a);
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
        a->autoBattleTimer -= 2;
        break;
    }
    if (fl) {
        if (!(fl & 0x8000)) {
            if (((int)a->flags) & 0x14000) {
                a->blinkTime = 0x96;
                if ((((int)a->flags) & 0x4000) && a->partner)
                    a->partner->blinkTime = 0x96;
            }
            if (((int)a->stateFlags) & 0x30000) {
                if (((int)a->flags) & 0x10000) {
                    if (a->leader)
                        a->leader->aiEvents |= 0x200;
                } else {
                    a->aiEvents |= 0x200;
                }
            }
        }
        if (fieldObj->flags & 0x400000) {
            GameCamera_StartShakeEx((int)g_Camera, 0.0f, 4, 0x1E, 1.25f, 0.75f, 0.75f, 100.0f, 100.0f);
        } else if (a->kind) {
            Actor *p = Actor_FindByKind(0);
            if (p) {
                if (Chara_GetLevel(p) - Chara_GetLevel(a) >= 5) {
                    if (!(*((int *)a->settings) & 0x8000)) {
                        a->flags |= 0x80;
                        Actor_SetAction(a, 17, 0);
                    }
                    goto end;
                } else if (((Actor *)fieldObj->actor) && !((Actor *)fieldObj->actor)->group &&
                           (FieldStatus_GetFlags() & 0x80)) {
                    a->safeTime = 0xE1;
                    st |= 0x40;
                    FieldTrap_SpawnStan(a);
                } else {
                    a->safeTime = 0x96;
                    FieldTrap_SpawnStan(a);
                }
                if ((((int)a->flags) & 0x4000) && a->partner) {
                    a->partner->safeTime = a->safeTime;
                    FieldTrap_SpawnStan(a->partner);
                }
            }
        }
    end:
        a->stateFlags |= fl;
        a->reactions = st;
        if ((((int)a->flags) & 0x4000) && a->partner) {
            a->partner->stateFlags |= fl;
            a->partner->reactions = st;
        }
        if ((((int)a->flags) & 0x4000) && a->partner && Chara_GetHp(a->partner) <= 0)
            Chara_SetHp(a->partner, 1);
    }
    if (fieldObj->flags & 0x4000000)
        a->aiEvents |= 0x80;
    else if (fieldObj->flags & 0x400000)
        a->aiEvents |= 0x40;
    fieldObj->flags |= 0x200;
    Actor_AddHitId(a, fieldObj->serial);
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
    return;
}
