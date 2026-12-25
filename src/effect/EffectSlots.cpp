#include "game/actor_funcs.h"
#include "game/effect.h"
#include "game/effect_bone_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_globals.h"
#include "game/effect_slot.h"
#include "game/effect_slots_funcs.h"
#include "game/effect_slots_globals.h"
#include "game/effect_system_funcs.h"
#include "game/event_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/file_funcs.h"

extern "C" {
extern int D_08B6CA70[1];
extern int D_08A2B550;
extern char EffectSlot_Ctor[];
extern int __vec_new(void *, int, int, void *);
}

EffectSlot *EffectSlots_Find(Effect *k)
{
    EffectSlot *e = g_EffectSlots;
    for (int i = 0; i < 36; i++, e++) {
        if ((int)e->effect == 0)
            continue;
        if ((int)e->effect == (int)k)
            return e;
    }
    return 0;
}

void EffectSlots_Clear(void)
{
    int i;
    EffectSlot *e;
    int j;
    for (i = 0, e = g_EffectSlots; i < 36; i++, e++) {
        if (e->effect) {
            Effect_Delete(e->effect);
            *e = EffectSlot();
        }
    }
    for (j = 0; j < D_08A2B550; j++) {
        if (D_08B6CA70[j]) {
            EffectSystem_RemovePack(D_08B6CA70[j]);
            File_Free((void *)D_08B6CA70[j]);
            D_08B6CA70[j] = 0;
        }
    }
    D_08A2B550 = 0;
}

void EffectSlots_SpawnAt(int key, Vec3 *v)
{
    Effect *o = EffectSystem_Create(key, 1);
    if (o)
        o->position = *v;
}

Effect *EffectSlots_Attach(int p0, int p1, int p2, int p3, float f0)
{
    Effect *t;
    struct EffectSlot *sub;
    if (p1 == -1) {
        return 0;
    }
    t = (Effect *)EffectSystem_CreateWithCallback(p1, 1, (unsigned char *)FieldEffect_Add);
    sub = 0;
    if (t) {
        if (f0 >= 0.0f) {
            sub = EffectSlots_Find(t);
            sub->time = f0;
        }
        t->bone = p2;
        t->target = (void *)p0;
        switch (p3) {
        case 2:
            t->callbackFlags |= g_EffectCallbackAfterFlag;
            t->updateCallback = (void *)EffectBone_MoveParticles;
            t->updateArg = 0;
            break;
        case 3:
            if (sub) {
                t->updateCallback = (void *)FieldEffect_UpdateMode3;
                t->updateArg = &sub->time;
            } else {
                t->updateCallback = (void *)FieldEffect_UpdateMode3;
                t->updateArg = 0;
            }
            break;
        case 4:
            if (sub) {
                t->updateCallback = (void *)FieldEffect_UpdateMode4;
                t->updateArg = &sub->time;
            } else {
                t->updateCallback = (void *)FieldEffect_UpdateMode4;
                t->updateArg = 0;
            }
            break;
        case 5:
            if (sub) {
                t->updateCallback = (void *)FieldEffect_UpdateMode5;
                t->updateArg = &sub->time;
            } else {
                t->updateCallback = (void *)FieldEffect_UpdateMode5;
                t->updateArg = 0;
            }
            break;
        case 6:
            if (sub) {
                t->updateCallback = (void *)FieldEffect_UpdateMode6;
                t->updateArg = &sub->time;
            } else {
                t->updateCallback = (void *)FieldEffect_UpdateMode6;
                t->updateArg = 0;
            }
            break;
        case 7:
            t->callbackFlags |= g_EffectCallbackAfterFlag;
            if (sub) {
                t->updateCallback = (void *)FieldEffect_UpdateMode7;
                t->updateArg = &sub->time;
            } else {
                t->updateCallback = (void *)FieldEffect_UpdateMode7;
                t->updateArg = 0;
            }
            break;
        }
    }
    return t;
}

int EffectSlots_IsEventEffect(void *arg0)
{
    int temp_v0;
    int var_s0;
    int var_v0;

    temp_v0 = Event_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_s0 = 0;
        if (Event_HasEffectFile((Event *)temp_v0, *(*(int **)((char *)arg0 + 8))) != 0) {
            var_s0 = 1;
        }
        var_v0 = var_s0;
    }
    return var_v0;
}

int EffectSlots_Spawn(void *arg)
{
    void *key = EffectSystem_Create((int)arg, 1);
    int result = -1;
    int i;
    EffectSlot *slot;
    for (i = 0, slot = g_EffectSlots; i < 36; ++i, ++slot) {
        if (slot->effect == key)
            break;
        if (!slot->effect) {
            slot->effect = (Effect *)key;
            slot->id = (int)EffectSlots_IsEventEffect(key);
            result = i;
            break;
        }
    }
    return result;
}

void EffectSlots_Add(void *p)
{
    int i;
    EffectSlot *s = g_EffectSlots;
    for (i = 0; i < 36; i++, s++) {
        if (s->effect == p)
            break;
        if (!s->effect) {
            s->effect = (Effect *)p;
            s->id = EffectSlots_IsEventEffect(p);
            break;
        }
    }
}

void EffectSlots_DeleteById(int key)
{
    int i;
    EffectSlot *e;
    for (i = 0, e = g_EffectSlots; i < 36; i++, e++) {
        if (e->effect && e->effect->key == key) {
            Effect_Delete(e->effect);
            *e = EffectSlot();
        }
    }
}

void EffectSlots_DeleteByKey2(int key)
{
    int i;
    EffectSlot *e;
    for (i = 0, e = g_EffectSlots; i < 36; i++, e++) {
        if (e->effect && e->effect->key2 == key) {
            Effect_Delete(e->effect);
            *e = EffectSlot();
            break;
        }
    }
}

void EffectSlots_DeleteFirstByActor(char *name, int arg1)
{
    void *a = Actor_FindByName(name);
    EffectSlot *s = g_EffectSlots;
    for (int i = 0; i < 36; i++, s++) {
        if (s->effect && s->effect->target == a) {
            Effect_Delete(s->effect);
            *s = EffectSlot();
            break;
        }
    }
}

void EffectSlots_DeleteEventEffects(void)
{
    int i;
    EffectSlot *e;
    for (i = 0, e = g_EffectSlots; i < 36; i++, e++) {
        if (e->effect && e->id == 1) {
            Effect_Delete(e->effect);
            *e = EffectSlot();
        }
    }
}

void EffectSlots_DeleteByTarget(int key)
{
    int i;
    EffectSlot *e;
    for (i = 0, e = g_EffectSlots; i < 36; i++, e++) {
        if (e->effect && ((int)e->effect->target) == key) {
            Effect_Delete(e->effect);
            *e = EffectSlot();
        }
    }
}

void EffectSlots_Delete(void *o)
{
    int i;
    EffectSlot *e;
    for (i = 0, e = g_EffectSlots; i < 36; i++, e++) {
        if (e->effect && e->effect == o) {
            Effect_Delete(e->effect);
            *e = EffectSlot();
            break;
        }
    }
}

struct Count {
    int v;
};

int EffectSlots_CountById(int id)
{
    int n = 0;
    for (int i = 0; i < 0x24; i++) {
        if (g_EffectSlots[i].effect && g_EffectSlots[i].effect->key == id)
            n++;
    }
    Count c;
    c.v = n;
    return c.v;
}

int EffectSlots_CountByActor(int a)
{
    int n = 0;
    int id = (int)Actor_FindByName((const char *)a);
    int i;
    for (i = 0; i < 0x24; i++) {
        if (g_EffectSlots[i].effect && g_EffectSlots[i].effect->target == (void *)id)
            n++;
    }
    return n;
}

Effect *EffectSlots_GetById(int key, int n)
{
    int k = 0;
    Effect *r = 0;
    int i;
    for (i = 0; i < 0x24; i++) {
        Effect *o = g_EffectSlots[i].effect;
        if (o == 0)
            continue;
        if (o->key != key)
            continue;
        if (k == n) {
            r = o;
            break;
        }
        k++;
    }
    return r;
}

Effect *EffectSlots_GetByActor(int a, int nth)
{
    int n = 0;
    Effect *r = 0;
    int id = (int)Actor_FindByName((const char *)a);
    int i;
    for (i = 0; i < 0x24; i++) {
        if (g_EffectSlots[i].effect && g_EffectSlots[i].effect->target == (void *)id) {
            if (n == nth) {
                r = g_EffectSlots[i].effect;
                break;
            }
            n++;
        }
    }
    return r;
}

struct P {
    void *a;
    void *b;
    void *c;

    bool Ready() const { return a && b && c; }
};

void EffectSlots_RemoveFinished(void)
{
    EffectSlot *e;
    int i;
    for (i = 0, e = g_EffectSlots; i < 0x24; i++, e++) {
        if (((P *)e->effect) && !((P *)e->effect)->Ready())
            *e = EffectSlot();
    }
}

#define NULL 0

void *EffectSlots_FindById(int arg0)
{
    int *var_a1;
    int var_a2;
    void *temp_v0;

    var_a2 = 0;
    var_a1 = (int *)&g_EffectSlots;
loop_1:
    temp_v0 = (*(void **)((char *)var_a1 + 4));
    if ((temp_v0 == NULL) || ((*(int *)((char *)temp_v0 + 0x160)) != arg0)) {
        var_a2 += 1;
        var_a1 += 4;
        if (var_a2 >= 0x24) {
            return NULL;
        }
        goto loop_1;
    }
    return temp_v0;
}

void *EffectSlots_FindByKey2(int arg0)
{
    int *var_a1;
    int var_a2;
    void *temp_v0;

    var_a2 = 0;
    var_a1 = (int *)&g_EffectSlots;
loop_1:
    temp_v0 = (*(void **)((char *)var_a1 + 4));
    if ((temp_v0 == NULL) || ((*(int *)((char *)temp_v0 + 0x164)) != arg0)) {
        var_a2 += 1;
        var_a1 += 4;
        if (var_a2 >= 0x24) {
            return NULL;
        }
        goto loop_1;
    }
    return temp_v0;
}

void EffectSlots_InitGlobal(void)
{
    __vec_new((&g_EffectSlots), 0x24, 0x10, (&EffectSlot_Ctor));
}
