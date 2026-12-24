#include "game/choice.h"
#include "game/mob.h"
#include "game/choice_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/mob_funcs.h"
#include "game/pad_funcs.h"
#include "game/sound_funcs.h"
#include "game/task_funcs.h"
#include "game/layout_funcs.h"
#include "game/sound_globals.h"

typedef struct Pad {
    char pad00[0x54];
    int circlePressed;
} Pad;

extern "C" {
extern Pad g_Pad;
}

static inline bool Pad_Check(Pad *p)
{
    return p->circlePressed == 0;
}

static inline void PlaySe(int id, int b)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, b, 0, 0x7F, 0x40);
}

static inline void PlaySeB(int id, bool b)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, b ? 1 : 0, 0, 0x7F, 0x40);
}

static inline void PlaySe2(int b, int id)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, b, 0, 0x7F, 0x40);
}

void Choice_UpdateInput(Choice *a0)
{
    switch (a0->step) {
    case 0:
        Mob_Play((Mob *)(int)((Mob *)a0->mob), -1, 3, 0);
        a0->step = 1;
        break;
    case 1:
        if (((Mob *)a0->mob)->time == 0x700) {
            PlaySeB(0xF, false);
        }
        if (((Mob *)a0->mob)->time >= (a0->rowCount << 8) + 0xF00 || (((Mob *)a0->mob)->flags & 2)) {
            a0->step = 10;
        }
        break;
    case 10: {
        int moved = 0;
        if (Pad_Check(&g_Pad)) {
            if (a0->disabled[a0->row]) {
                PlaySeB(7, true);
            } else {
                a0->step = 0x14;
                PlaySeB(3, false);
                Mob_Play((Mob *)(int)((Mob *)a0->mob), -1, 4, 0);
            }
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, 2) && a0->rowCount >= 2) {
            a0->row--;
            if (a0->row < 0) {
                a0->row = a0->rowCount - 1;
            }
            moved = 1;
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, 4) && a0->rowCount >= 2) {
            a0->row++;
            if (a0->row >= a0->rowCount) {
                a0->row = 0;
            }
            moved = 1;
        }
        if (moved) {
            Choice_PositionCursor(a0);
            PlaySeB(2, true);
        }
        break;
    }
    case 0x14:
        if (((Mob *)a0->mob)->flags & 2) {
            a0->flags |= 1;
            Task_SetEnabled((Task *)a0, 0);
            MenuIndicator_Release((Layout *)((int *)&a0->surface));
        }
        break;
    }
}
