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
    g_BattleFadeEffect = fade;
    return fade;
}

void BattleFade_Dtor(BattleFade *fade, int flag)
{
    if (fade) {
        g_BattleFadeEffect = 0;
        if (flag & 1)
            Mem_Free(fade);
    }
}

inline bool Going(const BattleFade *self)
{
    return self->length != self->time;
}

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

inline int Lerp(const int &from, const int &to, const int &steps, const int &step)
{
    unsigned char red = (from >> 0 & 0xFFu) + (int)((to >> 0 & 0xFF) - (from >> 0 & 0xFFu)) / (float)steps * step;
    unsigned char green = (from >> 8 & 0xFFu) + (int)((to >> 8 & 0xFF) - (from >> 8 & 0xFFu)) / (float)steps * step;
    unsigned char blue = (from >> 16 & 0xFFu) + (int)((to >> 16 & 0xFF) - (from >> 16 & 0xFFu)) / (float)steps * step;
    unsigned char alpha = (from >> 24 & 0xFFu) + (int)((to >> 24 & 0xFF) - (from >> 24 & 0xFFu)) / (float)steps * step;
    return (alpha << 24 | blue << 16) | (green << 8 | red);
}

void BattleFade_Update(BattleFade *view)
{
    if (view->length > -1) {
        if (Going(view)) {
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
