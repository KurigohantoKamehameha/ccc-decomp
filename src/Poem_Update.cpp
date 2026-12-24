#include "game/layout.h"

extern "C" {
typedef struct Eff { char pad00[0x90]; short flags; } Eff;
typedef struct Step { int motion; int voice; } Step;
typedef struct Seq { Step *steps; int f04; int delay; } Seq;

typedef struct Obj {
    char pad00[0x48]; char lightSource[8]; Layout title; Layout poem; char fade[0x30]; int state; int kind; char pad148[8]; Eff *startEffect; int f154; int step; int count; int voice; int delay;
} Obj;
extern int g_LayoutHidden;
extern Seq D_089BD460[1];
extern void *g_Sound;
Eff *EffectSystem_Create(int, int);
void Se_Play(int);
int EffectSystem_IsAlive(Eff *);
int Layout_PlayMotion(Layout *, int, int, int);
void Layout_ClearFlags(Layout *, int);
int Layout_IsMotionStop(Layout *);
void Layout_SetFlags(Layout *, int);
void Layout_Update(Layout *);
void EffectFollow_SetTarget(void *);
void Sound_PlayVoice(void *, int, int, unsigned char, int, int);
void Poem_UpdateLight(Obj *);
int Sound_IsStreamPlaying(void *, int);
void EffectFollow_ClearTarget(void);
void Poem_Detach(void);
void FadeRect_Update(void *);
static inline void PlayVoice(int id) {
    int z = 0;
    Sound_PlayVoice(g_Sound, id, 1, z, 0, 0x7F);
}
void Poem_Update(Obj *o) {
    switch (o->state) {
    case 0:
        o->startEffect = EffectSystem_Create(0x203203C, 1);
        if (o->startEffect) {
            o->startEffect->flags |= 0x4000;
        }
        Se_Play(0x21F);
        o->state++;
        break;
    case 1:
        if (o->startEffect) {
            if (!EffectSystem_IsAlive(o->startEffect)) {
                o->startEffect = 0;
                o->state++;
            }
        } else {
            o->state++;
        }
        break;
    case 2:
        Layout_PlayMotion(&o->title, 0, 1, 0);
        Layout_ClearFlags(&o->title, g_LayoutHidden);
        o->state++;
        break;
    case 3:
        if (Layout_IsMotionStop(&o->title)) {
            Layout_SetFlags(&o->title, g_LayoutHidden);
            o->state++;
        }
        break;
    case 4:
        Layout_PlayMotion(&o->poem, 0, 1, 0);
        Layout_ClearFlags(&o->poem, g_LayoutHidden);
        EffectFollow_SetTarget(o->lightSource);
        o->state++;
        break;
    case 5: {
        Seq *seq = &D_089BD460[o->kind];
        Step *st = &seq->steps[o->step];
        int voice = st->voice;
        int motion = st->motion;
        int delay = seq->delay;
        if (voice < 0) {
            Layout_PlayMotion(&o->poem, motion, 1, 0);
            o->state = 7;
        } else if (o->step < o->count) {
            o->voice = voice;
            o->delay = delay;
            if (o->delay <= 0) PlayVoice(voice);
            Layout_PlayMotion(&o->poem, motion, 1, 0);
            o->step++;
            o->state = 6;
        }
        Poem_UpdateLight(o);
        break;
    }
    case 6:
        if (--o->delay == 0) {
            o->delay = -1;
            PlayVoice(o->voice);
        } else if (!Sound_IsStreamPlaying(g_Sound, 1) && Layout_IsMotionStop(&o->poem)) {
            o->state = 5;
        }
        Poem_UpdateLight(o);
        break;
    case 7:
        if (Layout_IsMotionStop(&o->poem)) {
            Layout_SetFlags(&o->poem, g_LayoutHidden);
            o->state = 8;
        } else {
            Poem_UpdateLight(o);
        }
        break;
    case 8:
        EffectFollow_ClearTarget();
        Poem_Detach();
        return;
    }
    FadeRect_Update(o->fade);
    Layout_Update(&o->title);
    Layout_Update(&o->poem);
}
}
