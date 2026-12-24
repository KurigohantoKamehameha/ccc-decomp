#include "game/layout.h"

typedef struct { char p[0x290]; Layout layout; char pad2F0[0x54]; int f344, left, shown; } S;
extern int g_OsiokiHp;
extern void Layout_PlayMotion(Layout *, int, int, int);
void Osioki_ApplyDamage(S *s, int n)
{
    if (s->left > 0) {
        int left = s->left - n;
        s->f344 = 0;
        if (left < 0) {
            s->left = 0;
            s->shown = left + n;
        } else {
            s->left = left;
            s->shown = n;
        }
        g_OsiokiHp = s->left;
        Layout_PlayMotion(&s->layout, 13, 1, 0);
    }
}
