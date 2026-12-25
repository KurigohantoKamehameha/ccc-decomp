#include "game/layout.h"
#include "game/effect.h"
#include "game/poem.h"
#include "game/effect_follow_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/layout_funcs.h"
#include "game/poem_funcs.h"
#include "game/se_funcs.h"
#include "game/sound_funcs.h"
#include "game/layout_globals.h"
#include "game/sound_globals.h"
extern "C" {
typedef struct Step {
    int motion;
    int voice;
} Step;

typedef struct Seq {
    Step *steps;
    int f04;
    int delay;
} Seq;

extern Seq D_089BD460[1];

static inline void PlayVoice(int id)
{
    int z = 0;
    Sound_PlayVoice((SoundView *)g_Sound, id, 1, z, 0, 0x7F);
}

void Poem_Update(Poem *o)
{
    switch (o->phase) {
    case 0:
        o->startEffect = EffectSystem_Create(0x203203C, 1);
        if (((Effect *)o->startEffect)) {
            ((Effect *)o->startEffect)->flags |= 0x4000;
        }
        Se_Play(0x21F);
        o->phase++;
        break;
    case 1:
        if (((Effect *)o->startEffect)) {
            if (!EffectSystem_IsAlive((int)((Effect *)o->startEffect))) {
                o->startEffect = 0;
                o->phase++;
            }
        } else {
            o->phase++;
        }
        break;
    case 2:
        Layout_PlayMotion(&o->title, 0, 1, 0);
        Layout_ClearFlags(&o->title, g_LayoutHidden);
        o->phase++;
        break;
    case 3:
        if (Layout_IsMotionStop(&o->title)) {
            Layout_SetFlags(&o->title, g_LayoutHidden);
            o->phase++;
        }
        break;
    case 4:
        Layout_PlayMotion(&o->poem, 0, 1, 0);
        Layout_ClearFlags(&o->poem, g_LayoutHidden);
        EffectFollow_SetTarget((int)o->lightSource);
        o->phase++;
        break;
    case 5: {
        Seq *seq = &D_089BD460[o->kind];
        Step *st = &seq->steps[o->step];
        int voice = st->voice;
        int motion = st->motion;
        int delay = seq->delay;
        if (voice < 0) {
            Layout_PlayMotion(&o->poem, motion, 1, 0);
            o->phase = 7;
        } else if (o->step < o->count) {
            o->voice = voice;
            o->delay = delay;
            if (o->delay <= 0)
                PlayVoice(voice);
            Layout_PlayMotion(&o->poem, motion, 1, 0);
            o->step++;
            o->phase = 6;
        }
        Poem_UpdateLight(o);
        break;
    }
    case 6:
        if (--o->delay == 0) {
            o->delay = -1;
            PlayVoice(o->voice);
        } else if (!Sound_IsStreamPlaying((Sound *)g_Sound, 1) && Layout_IsMotionStop(&o->poem)) {
            o->phase = 5;
        }
        Poem_UpdateLight(o);
        break;
    case 7:
        if (Layout_IsMotionStop(&o->poem)) {
            Layout_SetFlags(&o->poem, g_LayoutHidden);
            o->phase = 8;
        } else {
            Poem_UpdateLight(o);
        }
        break;
    case 8:
        EffectFollow_ClearTarget();
        Poem_Detach();
        return;
    }
    FadeRect_Update((Rect *)o->fade);
    Layout_Update(&o->title);
    Layout_Update(&o->poem);
}
}
