#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/layout_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/scroll_bar_state_funcs.h"
#include "game/sound_funcs.h"

struct BarData {
    int a, b, c, d;
    float e, f, g, h, i, j;
    int k, l, m, n, o, p;
};
struct Bar;

struct Bar : BarData {
    ~Bar() { ScrollBarState_Dtor(this, 2); }

    Bar() {}

    void Set(const BarData *p)
    {
        BarData r;
        ScrollBarState_Assign(&r, p);
        *(BarData *)this = r;
    }

    Bar(const BarData &o) { *(BarData *)this = o; }
};

extern "C" {
extern void *g_Sound;
extern unsigned char g_BattleHelpVisible, g_SupportOpenHeld;

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

void BattleHud_OpenSupport(BattleHud *hud, bool on)
{
    if (on) {
        Layout_PlayMotion(&hud->supportLayout, 6, 1, 0);
        hud->supportFlags |= 1;
        Play(0x1E, 1);
        int n = BattleHud_CountSupport(0);
        ScrollBar_SetupEx((ScrollBar *)((BarData *)hud->scrollBar), 126.0f, n * 21, 0xFF92C928, 0xFF293E00, n, 0, 14);
        BarData t, r;
        ScrollBarState_Assign(&r, (BarData *)hud->scrollBar);
        t = r;
        *(BarData *)hud->scrollStates = t;
        ScrollBarState_Dtor(&t, 2);
        hud->supportKind = 0;
    } else {
        hud->supportFlags &= ~1;
        g_BattleHelpVisible = 0;
        if (g_SupportOpenHeld) {
            Battle *b = Battle_Get();
            if (b) {
                int i = b->actionIdx - 1;
                hud->supportMarks[i].on = 1;
                hud->supportMarks[i].time = 0;
            }
        }
        g_SupportOpenHeld = 0;
        hud->supportKind = 0;
    }
    for (int i = 0; i < 3; i++) {
        hud->supportRow[i] = 0;
        hud->supportCursor[i] = 0;
    }
    hud->supportSkillSlot = 0;
    hud->blinkOn[0] = 0;
    hud->blinkTimer[0] = 0;
}
}
