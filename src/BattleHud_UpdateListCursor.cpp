extern "C" {
#include "game/pad.h"
#include "game/battle_hud_funcs.h"
#include "game/pad_funcs.h"
#include "game/sound_funcs.h"
#include "game/battle_hud_globals.h"
#include "game/sound_globals.h"
extern int g_BattleListFlags;
}

inline bool Held(Pad *p, int i)
{
    return p->btn[i].pressed == 0 || p->btn[i].pressed == 1;
}

inline int Min(int a, int b)
{
    return a < b ? a : b;
}

inline void Touch()
{
    g_BattleHelpVisible = 0;
    g_BattleListFlags |= 1;
}

inline void Play2(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

void BattleHud_UpdateListCursor(void *s, int *cur, int *top)
{
    int n = BattleHud_CountSupport((int)s);
    int rows = Min(n, 6);
    if (n > 0) {
        int old = *cur;
        if (!Held(&g_Pad, 2) && !Held(&g_Pad, 4))
            g_BattleListFlags &= ~1;
        if (Pad_IsFastRepeat((PadRepeat *)&g_Pad, 2)) {
            --*cur;
            if (*cur < 0) {
                if (g_BattleListFlags & 1) {
                    *top = 0;
                    *cur = 0;
                } else {
                    *cur = n - 1;
                    *top = rows - 1;
                }
            } else {
                --*top;
                if (*cur <= 0) {
                    *top = 0;
                    *cur = 0;
                } else
                    *top = *top < 1 ? 1 : *top;
            }
            Touch();
        } else if (Pad_IsFastRepeat((PadRepeat *)&g_Pad, 4)) {
            ++*cur;
            if (*cur >= n) {
                if (g_BattleListFlags & 1) {
                    *cur = n - 1;
                    *top = rows - 1;
                } else {
                    *top = 0;
                    *cur = 0;
                }
            } else {
                ++*top;
                if (*cur >= n - 1) {
                    *cur = n - 1;
                    *top = rows - 1;
                } else if (*top >= rows - 1)
                    *top = rows - 2;
            }
            Touch();
        }
        if (*cur != old)
            Play2(2, 1);
    }
}
