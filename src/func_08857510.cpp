extern "C" {
#include "game/battle.h"
typedef struct G64 { char p[0x54]; int f54; char p58[4]; int f5C; } G64;
typedef struct O { char p[0x85C]; int mode; char p860[4]; int f864; } O;
extern G64 D_08B64380;
inline bool IsZero(int v) { return v == 0; }
extern void *g_Sound;
extern int Sound_PlaySeIndex(void *, int, unsigned char, int, int, int);

int func_08857510(O *o)
{
    if (o->mode == 4) {
        G64 *g = &D_08B64380;
        if (IsZero(g->f54) || IsZero(g->f5C)) {
            int on = 1;
            Sound_PlaySeIndex(g_Sound, 4, on, 0, 0x7F, 0x40);
            return 1;
        }
    } else if (o->mode == 5 && o->f864 != 1) {
        Battle *b = Battle_Get();
        if (b) b->flags |= 0x8000;
        o->f864 = 1;
    }
    return 0;
}

}
