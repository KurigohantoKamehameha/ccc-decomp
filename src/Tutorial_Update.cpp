extern "C" {
#include "game/pad.h"
#include "game/tutorial.h"
extern void *g_Sound;
int Tutorial_LoadAssets(Tutorial *);
void GameState_Set(int);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
void ScreenFx_StartFade(int, int, int, int);

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == 0;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

inline int Lerp(const int &from, const int &to, int n, int t)
{
    unsigned char r2 = (from >> 0 & 0xFFu) + (int)((to >> 0 & 0xFF) - (from >> 0 & 0xFFu)) / (float)n * t;
    unsigned char g2 = (from >> 8 & 0xFFu) + (int)((to >> 8 & 0xFF) - (from >> 8 & 0xFFu)) / (float)n * t;
    unsigned char b2 = (from >> 16 & 0xFFu) + (int)((to >> 16 & 0xFF) - (from >> 16 & 0xFFu)) / (float)n * t;
    unsigned char a2 = (from >> 24 & 0xFFu) + (int)((to >> 24 & 0xFF) - (from >> 24 & 0xFFu)) / (float)n * t;
    return (a2 << 24 | b2 << 16) | (g2 << 8 | r2);
}

void Tutorial_Update(Tutorial *tutorial)
{
    if (tutorial->state == 7) {
        tutorial->done = 1;
        return;
    }
    switch (tutorial->state) {
    case 1:
        if (Tutorial_LoadAssets(tutorial)) {
            tutorial->fadeMode = 1;
            tutorial->fadeColor = 0;
            tutorial->fadeTime = 0;
            tutorial->fadeFrom = 0;
            tutorial->fadeTo = -1;
            tutorial->state = 3;
            if (tutorial->tutorialId != 31)
                GameState_Set(1);
        }
        break;
    case 3:
        if (tutorial->fadeTime >= 10) {
            tutorial->state = 4;
            tutorial->fadeMode = 0;
        }
        break;
    case 4:
        if (Hit(9)) {
            if (tutorial->tutorialId != 31)
                Play(3, false);
            if (++tutorial->page >= tutorial->pageCount) {
                tutorial->state = 5;
                tutorial->page = tutorial->pageCount - 1;
                tutorial->fadeMode = 1;
                tutorial->fadeColor = 0;
                tutorial->fadeTime = 0;
                if (tutorial->tutorialId == 31) {
                    tutorial->fadeMode = 2;
                    tutorial->fadeFrom = 0;
                    tutorial->fadeTo = 0xFF000000;
                } else {
                    tutorial->fadeFrom = -1;
                    tutorial->fadeTo = 0xFFFFFF;
                }
            }
        } else if (Hit(10) && tutorial->tutorialId != 31) {
            if (tutorial->page > 0) {
                tutorial->page--;
                Play(5, false);
            }
        }
        break;
    case 5:
        if (tutorial->fadeTime >= 10) {
            tutorial->state = 7;
            if (tutorial->tutorialId != 31)
                GameState_Set(0);
            else if (tutorial->tutorialId == 31)
                ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        }
        break;
    }
    if (tutorial->fadeMode) {
        tutorial->fadeTime++;
        tutorial->fadeTime = Clamp(tutorial->fadeTime, 0, 10);
        tutorial->fadeColor = Lerp(tutorial->fadeFrom, tutorial->fadeTo, 10, tutorial->fadeTime);
    }
}
}
