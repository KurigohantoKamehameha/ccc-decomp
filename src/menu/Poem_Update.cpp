#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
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
    REF(Step) steps;
    int f04;
    int delay;
} Seq;

extern Seq g_PoemSequences[UNSIZED];

static inline void PlayVoice(int id)
{
    int resume = 0;
    Sound_PlayVoice(g_Sound, id, 1, resume, 0, 0x7F);
}

void Poem_Update(Poem *poem)
{
    switch (poem->phase) {
    case 0:
        poem->startEffect = EffectSystem_Create(0x203203C, 1);
        if (poem->startEffect) {
            ((Effect *)poem->startEffect)->flags |= EFFECT_DRAWN_BACK;
        }
        Se_Play(0x21F);
        poem->phase++;
        break;
    case 1:
        if (poem->startEffect) {
            if (!EffectSystem_IsAlive((Addr)(poem->startEffect))) {
                poem->startEffect = 0;
                poem->phase++;
            }
        } else {
            poem->phase++;
        }
        break;
    case 2:
        Layout_PlayMotion(&poem->title, 0, 1, 0);
        Layout_ClearFlags(&poem->title, g_LayoutHidden);
        poem->phase++;
        break;
    case 3:
        if (Layout_IsMotionStop(&poem->title)) {
            Layout_SetFlags(&poem->title, g_LayoutHidden);
            poem->phase++;
        }
        break;
    case 4:
        Layout_PlayMotion(&poem->poem, 0, 1, 0);
        Layout_ClearFlags(&poem->poem, g_LayoutHidden);
        EffectFollow_SetTarget((Addr)&poem->lightSource);
        poem->phase++;
        break;
    case 5: {
        Seq *sequence = &g_PoemSequences[poem->kind];
        Step *step = &sequence->steps[poem->step];
        int voice = step->voice;
        int motion = step->motion;
        int delay = sequence->delay;
        if (voice < 0) {
            Layout_PlayMotion(&poem->poem, motion, 1, 0);
            poem->phase = 7;
        } else if (poem->step < poem->count) {
            poem->voice = voice;
            poem->delay = delay;
            if (poem->delay <= 0)
                PlayVoice(voice);
            Layout_PlayMotion(&poem->poem, motion, 1, 0);
            poem->step++;
            poem->phase = 6;
        }
        Poem_UpdateLight(poem);
        break;
    }
    case 6:
        if (--poem->delay == 0) {
            poem->delay = -1;
            PlayVoice(poem->voice);
        } else if (!Sound_IsStreamPlaying(g_Sound, 1) && Layout_IsMotionStop(&poem->poem)) {
            poem->phase = 5;
        }
        Poem_UpdateLight(poem);
        break;
    case 7:
        if (Layout_IsMotionStop(&poem->poem)) {
            Layout_SetFlags(&poem->poem, g_LayoutHidden);
            poem->phase = 8;
        } else {
            Poem_UpdateLight(poem);
        }
        break;
    case 8:
        EffectFollow_ClearTarget();
        Poem_Detach();
        return;
    }
    FadeRect_Update((Rect *)poem->fade);
    Layout_Update(&poem->title);
    Layout_Update(&poem->poem);
}
}
