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

EffectSlot *EffectSlots_Find(Effect *effect)
{
    EffectSlot *slot = g_EffectSlots;
    for (int i = 0; i < 36; i++, slot++) {
        if ((int)slot->effect == 0)
            continue;
        if ((int)slot->effect == (int)effect)
            return slot;
    }
    return 0;
}

void EffectSlots_Clear(void)
{
    int i;
    EffectSlot *slot;
    int j;
    for (i = 0, slot = g_EffectSlots; i < 36; i++, slot++) {
        if (slot->effect) {
            Effect_Delete(slot->effect);
            *slot = EffectSlot();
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
    Effect *effect = EffectSystem_Create(key, 1);
    if (effect)
        effect->position = *v;
}

Effect *EffectSlots_Attach(Actor *actor, int id, int bone, int mode, float range)
{
    Effect *effect;
    EffectSlot *slot;
    if (id == -1) {
        return 0;
    }
    effect = (Effect *)EffectSystem_CreateWithCallback(id, 1, (unsigned char *)FieldEffect_Add);
    slot = 0;
    if (effect) {
        if (range >= 0.0f) {
            slot = EffectSlots_Find(effect);
            slot->time = range;
        }
        effect->bone = bone;
        effect->target = actor;
        switch (mode) {
        case 2:
            effect->callbackFlags |= g_EffectCallbackAfterFlag;
            effect->updateCallback = (void *)EffectBone_MoveParticles;
            effect->updateArg = 0;
            break;
        case 3:
            if (slot) {
                effect->updateCallback = (void *)FieldEffect_UpdateMode3;
                effect->updateArg = &slot->time;
            } else {
                effect->updateCallback = (void *)FieldEffect_UpdateMode3;
                effect->updateArg = 0;
            }
            break;
        case 4:
            if (slot) {
                effect->updateCallback = (void *)FieldEffect_UpdateMode4;
                effect->updateArg = &slot->time;
            } else {
                effect->updateCallback = (void *)FieldEffect_UpdateMode4;
                effect->updateArg = 0;
            }
            break;
        case 5:
            if (slot) {
                effect->updateCallback = (void *)FieldEffect_UpdateMode5;
                effect->updateArg = &slot->time;
            } else {
                effect->updateCallback = (void *)FieldEffect_UpdateMode5;
                effect->updateArg = 0;
            }
            break;
        case 6:
            if (slot) {
                effect->updateCallback = (void *)FieldEffect_UpdateMode6;
                effect->updateArg = &slot->time;
            } else {
                effect->updateCallback = (void *)FieldEffect_UpdateMode6;
                effect->updateArg = 0;
            }
            break;
        case 7:
            effect->callbackFlags |= g_EffectCallbackAfterFlag;
            if (slot) {
                effect->updateCallback = (void *)FieldEffect_UpdateMode7;
                effect->updateArg = &slot->time;
            } else {
                effect->updateCallback = (void *)FieldEffect_UpdateMode7;
                effect->updateArg = 0;
            }
            break;
        }
    }
    return effect;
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

void EffectSlots_Add(Effect *effect)
{
    int i;
    EffectSlot *slot = g_EffectSlots;
    for (i = 0; i < 36; i++, slot++) {
        if (slot->effect == effect)
            break;
        if (!slot->effect) {
            slot->effect = effect;
            slot->id = EffectSlots_IsEventEffect(effect);
            break;
        }
    }
}

void EffectSlots_DeleteById(int key)
{
    int i;
    EffectSlot *slot;
    for (i = 0, slot = g_EffectSlots; i < 36; i++, slot++) {
        if (slot->effect && slot->effect->key == key) {
            Effect_Delete(slot->effect);
            *slot = EffectSlot();
        }
    }
}

void EffectSlots_DeleteByKey2(int key)
{
    int i;
    EffectSlot *slot;
    for (i = 0, slot = g_EffectSlots; i < 36; i++, slot++) {
        if (slot->effect && slot->effect->key2 == key) {
            Effect_Delete(slot->effect);
            *slot = EffectSlot();
            break;
        }
    }
}

void EffectSlots_DeleteFirstByActor(const char *name, int id)
{
    Actor *actor = Actor_FindByName(name);
    EffectSlot *slot = g_EffectSlots;
    for (int i = 0; i < 36; i++, slot++) {
        if (slot->effect && slot->effect->target == actor) {
            Effect_Delete(slot->effect);
            *slot = EffectSlot();
            break;
        }
    }
}

void EffectSlots_DeleteEventEffects(void)
{
    int i;
    EffectSlot *slot;
    for (i = 0, slot = g_EffectSlots; i < 36; i++, slot++) {
        if (slot->effect && slot->id == 1) {
            Effect_Delete(slot->effect);
            *slot = EffectSlot();
        }
    }
}

void EffectSlots_DeleteByTarget(int key)
{
    int i;
    EffectSlot *slot;
    for (i = 0, slot = g_EffectSlots; i < 36; i++, slot++) {
        if (slot->effect && ((int)slot->effect->target) == key) {
            Effect_Delete(slot->effect);
            *slot = EffectSlot();
        }
    }
}

void EffectSlots_Delete(void *o)
{
    int i;
    EffectSlot *slot;
    for (i = 0, slot = g_EffectSlots; i < 36; i++, slot++) {
        if (slot->effect && slot->effect == o) {
            Effect_Delete(slot->effect);
            *slot = EffectSlot();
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

int EffectSlots_CountByActor(const char *name)
{
    int n = 0;
    Actor *actor = Actor_FindByName(name);
    int i;
    for (i = 0; i < 0x24; i++) {
        if (g_EffectSlots[i].effect && g_EffectSlots[i].effect->target == actor)
            n++;
    }
    return n;
}

Effect *EffectSlots_GetById(int key, int n)
{
    int k = 0;
    Effect *effect = 0;
    int i;
    for (i = 0; i < 0x24; i++) {
        Effect *o = g_EffectSlots[i].effect;
        if (o == 0)
            continue;
        if (o->key != key)
            continue;
        if (k == n) {
            effect = o;
            break;
        }
        k++;
    }
    return effect;
}

Effect *EffectSlots_GetByActor(const char *name, int nth)
{
    int n = 0;
    Effect *effect = 0;
    int id = (int)Actor_FindByName(name);
    int i;
    for (i = 0; i < 0x24; i++) {
        if (g_EffectSlots[i].effect && g_EffectSlots[i].effect->target == (void *)id) {
            if (n == nth) {
                effect = g_EffectSlots[i].effect;
                break;
            }
            n++;
        }
    }
    return effect;
}

struct P {
    void *a;
    void *b;
    void *c;

    bool Ready() const { return a && b && c; }
};

void EffectSlots_RemoveFinished(void)
{
    EffectSlot *slot;
    int i;
    for (i = 0, slot = g_EffectSlots; i < 0x24; i++, slot++) {
        if (((P *)slot->effect) && !((P *)slot->effect)->Ready())
            *slot = EffectSlot();
    }
}

#define NULL 0

Effect *EffectSlots_FindById(int id)
{
    for (int i = 0; i < 36; i++) {
        Effect *effect = g_EffectSlots[i].effect;
        if (effect && effect->key == id)
            return effect;
    }
    return 0;
}

Effect *EffectSlots_FindByKey2(int key)
{
    for (int i = 0; i < 36; i++) {
        Effect *effect = g_EffectSlots[i].effect;
        if (effect && effect->key2 == key)
            return effect;
    }
    return 0;
}

void EffectSlots_InitGlobal(void)
{
    __vec_new((&g_EffectSlots), 0x24, 0x10, (&EffectSlot_Ctor));
}
