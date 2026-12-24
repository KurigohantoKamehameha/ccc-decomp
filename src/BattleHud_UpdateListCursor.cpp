#include "game/funcs.h"
extern "C" {
#include "game/pad.h"
unsigned char Pad_IsFastRepeat(Pad *, int);
extern int g_BattleListFlags;
extern unsigned char g_BattleHelpVisible;
extern void *g_Sound;
int BattleHud_CountSupport(void *);
void Sound_PlaySeIndex(void *, int, bool, bool, int, int);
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
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

extern "C" void BattleHud_UpdateListCursor(void *s, int *cur, int *top)
{
    int n = BattleHud_CountSupport(s);
    int rows = Min(n, 6);
    if (n > 0) {
        int old = *cur;
        if (!Held(&g_Pad, 2) && !Held(&g_Pad, 4))
            g_BattleListFlags &= ~1;
        if (Pad_IsFastRepeat(&g_Pad, 2)) {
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
        } else if (Pad_IsFastRepeat(&g_Pad, 4)) {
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
