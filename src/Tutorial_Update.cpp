extern "C" {
#include "game/pad.h"
struct S { char p[0x34]; unsigned char f34; char q[0x13]; int page, state, idx, count, mode, timer, from, to, cur; };
extern void *g_Sound;
int Tutorial_LoadAssets(S *); void GameState_Set(int); void Sound_PlaySeIndex(void *, int, bool, int, int, int); void ScreenFx_StartFade(int, int, int, int);
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : hi < v ? hi : v; }
inline int Lerp(const int &from, const int &to, int n, int t) {
unsigned char r2 = (from >> 0 & 0xFFu) + (int)((to >> 0 & 0xFF) - (from >> 0 & 0xFFu)) / (float)n * t;
unsigned char g2 = (from >> 8 & 0xFFu) + (int)((to >> 8 & 0xFF) - (from >> 8 & 0xFFu)) / (float)n * t;
unsigned char b2 = (from >> 16 & 0xFFu) + (int)((to >> 16 & 0xFF) - (from >> 16 & 0xFFu)) / (float)n * t;
unsigned char a2 = (from >> 24 & 0xFFu) + (int)((to >> 24 & 0xFF) - (from >> 24 & 0xFFu)) / (float)n * t;
return (a2 << 24 | b2 << 16) | (g2 << 8 | r2);
}
void Tutorial_Update(S *s)
{
    if (s->state == 7) {
        s->f34 = 1;
        return;
    }
    switch (s->state) {
    case 1:
        if (Tutorial_LoadAssets(s)) {
            s->mode = 1;
            s->cur = 0;
            s->timer = 0;
            s->from = 0;
            s->to = -1;
            s->state = 3;
            if (s->page != 31) GameState_Set(1);
        }
        break;
    case 3:
        if (s->timer >= 10) {
            s->state = 4;
            s->mode = 0;
        }
        break;
    case 4:
        if (Hit(9)) {
            if (s->page != 31) Play(3, false);
            if (++s->idx >= s->count) {
                s->state = 5;
                s->idx = s->count - 1;
                s->mode = 1;
                s->cur = 0;
                s->timer = 0;
                if (s->page == 31) {
                    s->mode = 2;
                    s->from = 0;
                    s->to = 0xFF000000;
                } else {
                    s->from = -1;
                    s->to = 0xFFFFFF;
                }
            }
        } else if (Hit(10) && s->page != 31) {
            if (s->idx > 0) {
                s->idx--;
                Play(5, false);
            }
        }
        break;
    case 5:
        if (s->timer >= 10) {
            s->state = 7;
            if (s->page != 31) GameState_Set(0);
            else if (s->page == 31) ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        }
        break;
    }
    if (s->mode) {
        s->timer++;
        s->timer = Clamp(s->timer, 0, 10);
        s->cur = Lerp(s->from, s->to, 10, s->timer);
    }
}
}
