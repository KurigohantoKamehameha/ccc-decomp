extern "C" {
#include "game/battle.h"
#include "game/layout_funcs.h"
typedef struct Hud { char p[0x180]; Layout lay; char p1E0[0x7EC - 0x1E0]; unsigned int f7EC; char p7F0[0x85C - 0x7F0]; int mode; char p860[0x870 - 0x860]; int last; int count; char p878[0xAE0 - 0x878]; int fAE0; } Hud;
extern void *g_Sound;
extern int Sound_PlaySeIndex(void *, int, unsigned char, int, int, int);
extern int func_088256C0(int, int);

void func_08858DE4(Hud *h)
{
    int changed;
    int v;
    Layout *l;
    h->mode = 3;
    {
        int on = 1;
        Sound_PlaySeIndex(g_Sound, 0x20, on, 0, 0x7F, 0x40);
    }
    changed = 0;
    v = func_088256C0(0, 0);
    l = &h->lay;
    if (v != h->last) {
        Battle *b;
        h->last = v;
        changed = 1;
        b = Battle_Get();
        if (b) {
            b->flags |= 0x200000;
            h->fAE0 = 0;
            h->f7EC |= 4;
        }
    }
    if (h->count <= 0) Layout_PlayMotion(l, 0xB, 1, 0);
    else if (changed) Layout_PlayMotion(l, 0xC, 1, 0);
    else Layout_PlayMotion(l, 0xD, 1, 0);
    h->count++;
}

}
