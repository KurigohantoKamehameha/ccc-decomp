#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"

struct BarData { int a, b, c, d; float e, f, g, h, i, j; int k, l, m, n, o, p; };
struct Bar;
extern "C" void ScrollBarState_Dtor(void *, int);
extern "C" void ScrollBarState_Assign(BarData *, const BarData *);
struct Bar : BarData { ~Bar() { ScrollBarState_Dtor(this, 2); } Bar() {} void Set(const BarData *p) { BarData r; ScrollBarState_Assign(&r, p); *(BarData *)this = r; } Bar(const BarData &o) { *(BarData *)this = o; } };
extern "C" {
extern void *g_Sound;
extern unsigned char g_BattleHelpVisible, g_SupportOpenHeld;
void Layout_PlayMotion(Layout *, int, int, int);
void Sound_PlaySeIndex(void *, int, bool, bool, int, int);
int BattleHud_CountSupport(void *);
void ScrollBar_SetupEx(BarData *, float, float, int, int, float, int, int);
void ScrollBarState_Assign(BarData *, const BarData *);
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
void BattleHud_OpenSupport(BattleHud *s, bool on)
{
    if (on) {
        Layout_PlayMotion(&s->l60, 6, 1, 0);
        s->f7EC |= 1;
        Play(0x1E, 1);
        int n = BattleHud_CountSupport(0);
        ScrollBar_SetupEx((BarData *)s->f980, 126.0f, n * 21, 0xFF92C928, 0xFF293E00, n, 0, 14);
        BarData t, r;
        ScrollBarState_Assign(&r, (BarData *)s->f980);
        t = r;
        *(BarData *)s->fA10 = t;
        ScrollBarState_Dtor(&t, 2);
        s->f7F4 = 0;
    } else {
        s->f7EC &= ~1;
        g_BattleHelpVisible = 0;
        if (g_SupportOpenHeld) {
            Battle *b = Battle_Get();
            if (b) {
                int i = b->actionIdx - 1;
                s->f8C0[i].on = 1;
                s->f8C0[i].time = 0;
            }
        }
        g_SupportOpenHeld = 0;
        s->f7F4 = 0;
    }
    for (int i = 0; i < 3; i++) {
        s->f804[i] = 0;
        s->f7F8[i] = 0;
    }
    s->f810 = 0;
    s->f7CC[0] = 0;
    s->f7D4[0] = 0;
}
}
