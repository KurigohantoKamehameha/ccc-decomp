#include "game/mob_layout.h"
#include "game/mob.h"
#include "game/backlog.h"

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
extern int g_GameState;
extern void *g_Sound;
int Field_HasFlag(int);
void Field_ClearFlag(int);
void Frame_SetEffectsBeforeUi(unsigned char);
int Mob_Play(Mob *, int, int, int);
unsigned char Pad_IsFastRepeat(Pad *, int);
void ScrollBar_ScrollUp(void *, int);
void ScrollBar_ScrollDown(void *, int);
void ScrollBar_Update(void *);
void ScrollBar_SetAlpha(void *, unsigned char);
void Mob_Update(Mob *);
void Mob_UpdateParts(MobLayout *, int, int, int);
void EffectSystem_SetPaused(int);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
}

inline void PlaySe(int id, bool b, int c, int d, int e)
{
    Sound_PlaySeIndex(g_Sound, id, b, c, d, e);
}

inline unsigned char Released(Pad *pad, int i)
{
    return pad->btn[i].pressed == 0;
}

extern "C" void Backlog_Update(Backlog *s)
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
        } else if (Pad_IsFastRepeat(pad, 2)) {
            dir = -1;
            s->scrollOffset += 24.0f;
        } else if (Pad_IsFastRepeat(pad, 4)) {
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
                    ScrollBar_ScrollUp(s->bar, 1);
                else
                    ScrollBar_ScrollDown(s->bar, 1);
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
        g_GameState = 0;
        EffectSystem_SetPaused(0);
        Frame_SetEffectsBeforeUi(0);
        return;
    }
    Mob_Update((Mob *)s->mob);
    Mob_UpdateParts(((MobLayout *)((Mob *)s->mob)->layout), 0, 0, 0);
    ScrollBar_Update(s->bar);
    It *it = &((It *)((MobLayout *)((Mob *)s->mob)->layout)->parts)[3];
    if (it)
        ScrollBar_SetAlpha(s->bar, it->alpha);
}
