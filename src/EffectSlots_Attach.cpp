#include "game/effect.h"
#include "game/effect_slot.h"

extern "C" {
extern unsigned short g_EffectCallbackAfterFlag;
void EffectBone_MoveParticles(void);
void FieldEffect_Add(void);
void FieldEffect_UpdateMode3(void);
void FieldEffect_UpdateMode4(void);
void FieldEffect_UpdateMode5(void);
void FieldEffect_UpdateMode6(void);
void FieldEffect_UpdateMode7(void);
Effect *EffectSystem_CreateWithCallback(int, int, void (*)(void));
struct EffectSlot *EffectSlots_Find(Effect *);

Effect *EffectSlots_Attach(int p0, int p1, int p2, int p3, float f0)
{
    Effect *t;
    struct EffectSlot *sub;
    if (p1 == -1) {
        return 0;
    }
    t = EffectSystem_CreateWithCallback(p1, 1, FieldEffect_Add);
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
}
