#include "game/mob_layout.h"
#include "game/mob.h"
#include "game/backlog.h"
#include "game/backlog_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/field_funcs.h"
#include "game/frame_funcs.h"
#include "game/mob_funcs.h"
#include "game/pad_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/sound_funcs.h"
#include "game/layout_funcs.h"
#include "game/sound_globals.h"
#include "game/save.h"

struct It {
    unsigned flags;
    char p[387];
    unsigned char alpha;
    char q[88];
};

struct Btn {
    int held;
    int pressed;
};

struct Pad {
    int f0, f4;
    Btn btn[12];
};

extern "C" {
extern Pad g_Pad;
}

inline void PlaySe(int id, bool b, int c, int d, int e)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, b, c, d, e);
}

inline unsigned char Released(Pad *pad, int i)
{
    return pad->btn[i].pressed == 0;
}

void Backlog_Update(Backlog *s)
{
    if (!Field_HasFlag(0x80))
        return;
    switch (s->step) {
    case 10:
        Frame_SetEffectsBeforeUi(1);
        s->step = 11;
        Mob_Play(((Mob *)s->mob), -1, 2, 0);
        break;
    case 11:
        if (((Mob *)s->mob)->flags & 2) {
            ((Mob *)s->mob)->flags |= 1;
            Mob_Play(((Mob *)s->mob), -1, 0, 0);
            s->step = 20;
        }
        break;
    case 20: {
        int dir = 0;
        int old = (int)s->scrollOffset;
        Pad *pad = &g_Pad;
        if (Released(pad, 11) || Released(pad, 10)) {
            s->step = 30;
            ((Mob *)s->mob)->flags &= ~1;
            Mob_Play(((Mob *)s->mob), -1, 1, 0);
            PlaySe(5, 0, 0, 0x7F, 0x40);
        } else if (Pad_IsFastRepeat((PadRepeat *)pad, 2)) {
            dir = -1;
            s->scrollOffset += 24.0f;
        } else if (Pad_IsFastRepeat((PadRepeat *)pad, 4)) {
            dir = 1;
            s->scrollOffset -= 24.0f;
        }
        if (dir) {
            if (s->scrollMax <= s->scrollOffset) {
                s->scrollOffset = s->scrollMax;
                if (s->scrollMax > 9.0f)
                    ((It *)((MobLayout *)((Mob *)s->mob)->layout)->parts)[4].flags |= 4;
            } else {
                if (s->scrollMax > 9.0f)
                    ((It *)((MobLayout *)((Mob *)s->mob)->layout)->parts)[4].flags &= ~4;
            }
            if (s->scrollOffset <= 0.0f) {
                s->scrollOffset = 0.0f;
                if (s->scrollMax > 9.0f)
                    ((It *)((MobLayout *)((Mob *)s->mob)->layout)->parts)[5].flags |= 4;
            } else {
                if (s->scrollMax > 9.0f)
                    ((It *)((MobLayout *)((Mob *)s->mob)->layout)->parts)[5].flags &= ~4;
            }
            if ((float)old != s->scrollOffset) {
                if (dir < 0)
                    ScrollBar_ScrollUp((ScrollBar *)s->bar, 1);
                else
                    ScrollBar_ScrollDown((ScrollBar *)s->bar, 1);
                PlaySe(2, 1, 0, 0x7F, 0x40);
            }
        }
        break;
    }
    case 30:
        if (((Mob *)s->mob)->flags & 2)
            s->step = 31;
        break;
    case 31:
        Field_ClearFlag(0x80);
        (*(int *)&g_GameState) = 0;
        EffectSystem_SetPaused(0);
        Frame_SetEffectsBeforeUi(0);
        return;
    }
    Mob_Update((Mob *)s->mob);
    Mob_UpdateParts(((MobLayout *)((Mob *)s->mob)->layout), 0, 0, 0);
    ScrollBar_Update((BarData *)s->bar);
    It *it = &((It *)((MobLayout *)((Mob *)s->mob)->layout)->parts)[3];
    if (it)
        ScrollBar_SetAlpha((ScrollBar *)s->bar, it->alpha);
}
