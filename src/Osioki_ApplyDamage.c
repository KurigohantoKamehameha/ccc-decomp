#include "game/layout.h"
#include "game/osioki.h"
extern int g_OsiokiHp;
extern void Layout_PlayMotion(Layout *, int, int, int);
void Osioki_ApplyDamage(Osioki *s, int n)
{
    if (s->hp > 0) {
        int left = s->hp - n;
        s->hpAnim = 0;
        if (left < 0) {
            s->hp = 0;
            s->damage = left + n;
        } else {
            s->hp = left;
            s->damage = n;
        }
        g_OsiokiHp = s->hp;
        Layout_PlayMotion(&s->hpLayout, 13, 1, 0);
    }
}
