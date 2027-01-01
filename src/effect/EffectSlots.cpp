#include "game/addr.h"
#include "game/unsized.h"
#include "game/actor_funcs.h"
#include "game/effect.h"
#include "game/effect_bone_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_globals.h"
#include "game/effect_slot.h"
#include "game/effect_slot_funcs.h"
#include "game/effect_slots_funcs.h"
#include "game/effect_slots_globals.h"
#include "game/effect_system_funcs.h"
#include "game/event_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/file_funcs.h"

extern "C" {
extern int g_LoadedEffectPacks[UNSIZED];
extern int g_LoadedEffectPackCount;
extern int __vec_new(void *, int, int, void *);
}

EffectSlot *EffectSlots_Find(Effect *effect)
{
    EffectSlot *slot = g_EffectSlots;
    for (int i = 0; i < 36; i++, slot++) {
        if ((Addr)slot->effect == 0)
            continue;
        if ((Addr)slot->effect == (Addr)effect)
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
    for (j = 0; j < g_LoadedEffectPackCount; j++) {
        if (g_LoadedEffectPacks[j]) {
            EffectSystem_RemovePack(g_LoadedEffectPacks[j]);
            File_Free((void *)AS_POINTER(g_LoadedEffectPacks[j]));
            g_LoadedEffectPacks[j] = 0;
        }
    }
    g_LoadedEffectPackCount = 0;
}

void EffectSlots_SpawnAt(int key, Vec3 *position)
{
    Effect *effect = EffectSystem_Create(key, 1);
    if (effect)
        effect->position = *position;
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
        case EFFECT_ATTACH_MOVE_PARTICLES:
            effect->callbackFlags |= g_EffectCallbackAfterFlag;
            effect->updateCallback = (void *)EffectBone_MoveParticles;
            effect->updateArg = 0;
            break;
        case EFFECT_ATTACH_FOLLOW_ACTOR:
            if (slot) {
                effect->updateCallback = (void *)FieldEffect_UpdateMode3;
                effect->updateArg = &slot->time;
            } else {
                effect->updateCallback = (void *)FieldEffect_UpdateMode3;
                effect->updateArg = 0;
            }
            break;
        case EFFECT_ATTACH_FOLLOW_BONE:
            if (slot) {
                effect->updateCallback = (void *)FieldEffect_UpdateMode4;
                effect->updateArg = &slot->time;
            } else {
                effect->updateCallback = (void *)FieldEffect_UpdateMode4;
                effect->updateArg = 0;
            }
            break;
        case EFFECT_ATTACH_PLACE_ONCE:
            if (slot) {
                effect->updateCallback = (void *)FieldEffect_UpdateMode5;
                effect->updateArg = &slot->time;
            } else {
                effect->updateCallback = (void *)FieldEffect_UpdateMode5;
                effect->updateArg = 0;
            }
            break;
        case EFFECT_ATTACH_FOLLOW_BONE_FIELD:
            if (slot) {
                effect->updateCallback = (void *)FieldEffect_UpdateMode6;
                effect->updateArg = &slot->time;
            } else {
                effect->updateCallback = (void *)FieldEffect_UpdateMode6;
                effect->updateArg = 0;
            }
            break;
        case EFFECT_ATTACH_MOVE_PARTICLES_FIELD:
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

int EffectSlots_IsEventEffect(void *effect)
{
    Addr event;
    int hasFile;
    int result;

    event = Event_Get();
    result = 0;
    if (event != 0) {
        hasFile = 0;
        if (Event_HasEffectFile((Event *)event, *(int *)((Effect *)effect)->pack) != 0) {
            hasFile = 1;
        }
        result = hasFile;
    }
    return result;
}

int EffectSlots_Spawn(void *arg)
{
    void *key = EffectSystem_Create((Addr)arg, 1);
    int result = -1;
    int i;
    EffectSlot *slot;
    for (i = 0, slot = g_EffectSlots; i < 36; ++i, ++slot) {
        if (slot->effect == key)
            break;
        if (!slot->effect) {
            slot->effect = (Effect *)key;
            slot->isEventEffect = (int)EffectSlots_IsEventEffect(key);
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
            slot->isEventEffect = EffectSlots_IsEventEffect(effect);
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
        if (slot->effect && slot->isEventEffect == 1) {
            Effect_Delete(slot->effect);
            *slot = EffectSlot();
        }
    }
}

void EffectSlots_DeleteByTarget(Addr target)
{
    int i;
    EffectSlot *slot;
    for (i = 0, slot = g_EffectSlots; i < 36; i++, slot++) {
        if (slot->effect && ((Addr)slot->effect->target) == target) {
            Effect_Delete(slot->effect);
            *slot = EffectSlot();
        }
    }
}

void EffectSlots_Delete(void *effect)
{
    int i;
    EffectSlot *slot;
    for (i = 0, slot = g_EffectSlots; i < 36; i++, slot++) {
        if (slot->effect && slot->effect == effect) {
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
    int count = 0;
    for (int i = 0; i < 0x24; i++) {
        if (g_EffectSlots[i].effect && g_EffectSlots[i].effect->key == id)
            count++;
    }
    Count holder;
    holder.v = count;
    return holder.v;
}

int EffectSlots_CountByActor(const char *name)
{
    int count = 0;
    Actor *actor = Actor_FindByName(name);
    int i;
    for (i = 0; i < 0x24; i++) {
        if (g_EffectSlots[i].effect && g_EffectSlots[i].effect->target == actor)
            count++;
    }
    return count;
}

Effect *EffectSlots_GetById(int key, int nth)
{
    int count = 0;
    Effect *effect = 0;
    int i;
    for (i = 0; i < 0x24; i++) {
        Effect *candidate = g_EffectSlots[i].effect;
        if (candidate == 0)
            continue;
        if (candidate->key != key)
            continue;
        if (count == nth) {
            effect = candidate;
            break;
        }
        count++;
    }
    return effect;
}

Effect *EffectSlots_GetByActor(const char *name, int nth)
{
    int count = 0;
    Effect *effect = 0;
    Addr actor = (Addr)Actor_FindByName(name);
    int i;
    for (i = 0; i < 0x24; i++) {
        if (g_EffectSlots[i].effect && g_EffectSlots[i].effect->target == (void *)actor) {
            if (count == nth) {
                effect = g_EffectSlots[i].effect;
                break;
            }
            count++;
        }
    }
    return effect;
}

static inline bool Effect_IsReady(Effect *effect)
{
    return effect->data && effect->list && effect->pack;
}

void EffectSlots_RemoveFinished(void)
{
    EffectSlot *slot;
    int i;
    for (i = 0, slot = g_EffectSlots; i < 0x24; i++, slot++) {
        if (slot->effect && !Effect_IsReady(slot->effect))
            *slot = EffectSlot();
    }
}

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

void *EffectSlot_Ctor(void *slotArg)
{
    EffectSlot *slot = (EffectSlot *)slotArg;
    slot->isEventEffect = -1;
    slot->effect = 0;
    slot->time = -1.0f;
    slot->f0C = -1;
    return slot;
}

void EffectSlots_InitGlobal(void)
{
    __vec_new(&g_EffectSlots, 0x24, 0x10, (void *)EffectSlot_Ctor);
}
