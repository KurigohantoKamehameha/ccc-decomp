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
void Tutorial_Update(Tutorial *tutorial)
{
    if (tutorial->f4C == 7) {
        tutorial->done = 1;
        return;
    }
    switch (tutorial->f4C) {
    case 1:
        if (Tutorial_LoadAssets(tutorial)) {
            tutorial->f58 = 1;
            tutorial->f68 = 0;
            tutorial->f5C = 0;
            tutorial->f60 = 0;
            tutorial->f64 = -1;
            tutorial->f4C = 3;
            if (tutorial->f48 != 31) GameState_Set(1);
        }
        break;
    case 3:
        if (tutorial->f5C >= 10) {
            tutorial->f4C = 4;
            tutorial->f58 = 0;
        }
        break;
    case 4:
        if (Hit(9)) {
            if (tutorial->f48 != 31) Play(3, false);
            if (++tutorial->f50 >= tutorial->f54) {
                tutorial->f4C = 5;
                tutorial->f50 = tutorial->f54 - 1;
                tutorial->f58 = 1;
                tutorial->f68 = 0;
                tutorial->f5C = 0;
                if (tutorial->f48 == 31) {
                    tutorial->f58 = 2;
                    tutorial->f60 = 0;
                    tutorial->f64 = 0xFF000000;
                } else {
                    tutorial->f60 = -1;
                    tutorial->f64 = 0xFFFFFF;
                }
            }
        } else if (Hit(10) && tutorial->f48 != 31) {
            if (tutorial->f50 > 0) {
                tutorial->f50--;
                Play(5, false);
            }
        }
        break;
    case 5:
        if (tutorial->f5C >= 10) {
            tutorial->f4C = 7;
            if (tutorial->f48 != 31) GameState_Set(0);
            else if (tutorial->f48 == 31) ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        }
        break;
    }
    if (tutorial->f58) {
        tutorial->f5C++;
        tutorial->f5C = Clamp(tutorial->f5C, 0, 10);
        tutorial->f68 = Lerp(tutorial->f60, tutorial->f64, 10, tutorial->f5C);
    }
}
}
