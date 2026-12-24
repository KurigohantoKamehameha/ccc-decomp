extern "C" {
#include "game/pad.h"
#include "game/tutorial.h"
extern void *g_Sound;
int Tutorial_LoadAssets(Tutorial *); void GameState_Set(int); void Sound_PlaySeIndex(void *, int, bool, int, int, int); void ScreenFx_StartFade(int, int, int, int);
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
void Tutorial_Update(Tutorial *s)
{
    if (s->f4C == 7) {
        s->done = 1;
        return;
    }
    switch (s->f4C) {
    case 1:
        if (Tutorial_LoadAssets(s)) {
            s->f58 = 1;
            s->f68 = 0;
            s->f5C = 0;
            s->f60 = 0;
            s->f64 = -1;
            s->f4C = 3;
            if (s->f48 != 31) GameState_Set(1);
        }
        break;
    case 3:
        if (s->f5C >= 10) {
            s->f4C = 4;
            s->f58 = 0;
        }
        break;
    case 4:
        if (Hit(9)) {
            if (s->f48 != 31) Play(3, false);
            if (++s->f50 >= s->f54) {
                s->f4C = 5;
                s->f50 = s->f54 - 1;
                s->f58 = 1;
                s->f68 = 0;
                s->f5C = 0;
                if (s->f48 == 31) {
                    s->f58 = 2;
                    s->f60 = 0;
                    s->f64 = 0xFF000000;
                } else {
                    s->f60 = -1;
                    s->f64 = 0xFFFFFF;
                }
            }
        } else if (Hit(10) && s->f48 != 31) {
            if (s->f50 > 0) {
                s->f50--;
                Play(5, false);
            }
        }
        break;
    case 5:
        if (s->f5C >= 10) {
            s->f4C = 7;
            if (s->f48 != 31) GameState_Set(0);
            else if (s->f48 == 31) ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        }
        break;
    }
    if (s->f58) {
        s->f5C++;
        s->f5C = Clamp(s->f5C, 0, 10);
        s->f68 = Lerp(s->f60, s->f64, 10, s->f5C);
    }
}
}
