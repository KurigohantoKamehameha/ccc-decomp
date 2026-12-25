#include "game/battle_fade.h"
#include "game/battle_fade_funcs.h"
#include "game/battle_fade_globals.h"
#include "game/battle_hud_funcs.h"
#include "game/mem_funcs.h"

void *BattleFade_Ctor(BattleFade *fade)
{
    fade->length = -1;
    fade->time = 0;
    fade->from = 0;
    fade->to = 0;
    fade->color = 0;
    g_BattleFadeEffect = (Effect *)fade;
    return fade;
}

void BattleFade_Dtor(int arg0, int arg1)
{
    if (arg0 != 0) {
        g_BattleFadeEffect = 0;
        if (arg1 & 1) {
            Mem_Free((void *)arg0);
        }
    }
}

struct BattleFadeView : BattleFade {
    bool Run() const { return length >= 0; }

    bool Going() const { return length != time; }
};

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

inline int Lerp(const int &from, const int &to, const int &n, const int &t)
{
    unsigned char r2 = (from >> 0 & 0xFFu) + (int)((to >> 0 & 0xFF) - (from >> 0 & 0xFFu)) / (float)n * t;
    unsigned char g2 = (from >> 8 & 0xFFu) + (int)((to >> 8 & 0xFF) - (from >> 8 & 0xFFu)) / (float)n * t;
    unsigned char b2 = (from >> 16 & 0xFFu) + (int)((to >> 16 & 0xFF) - (from >> 16 & 0xFFu)) / (float)n * t;
    unsigned char a2 = (from >> 24 & 0xFFu) + (int)((to >> 24 & 0xFF) - (from >> 24 & 0xFFu)) / (float)n * t;
    return (a2 << 24 | b2 << 16) | (g2 << 8 | r2);
}

void BattleFade_Update(BattleFadeView *view)
{
    if (view->length > -1) {
        if (view->Going()) {
            int to = view->to;
            view->color = Lerp(view->from, to, view->length, view->time);
        } else
            view->color = view->to;
        ++view->time;
        view->time = Clamp<int>(view->time, 0, view->length);
    }
}

void BattleFade_Draw(BattleFade *fade)
{
    if (fade->length >= 0)
        BattleHud_FillRect(fade->color, fade->blend, 0, 0xD, 0.0f, 0.0f, 480.0f, 272.0f);
}
