extern "C" {
#include "game/pad.h"
#include "game/title_screen.h"

struct S {
    char p[0x48];
    int state, step, installState, flags, idleTimer, bgm;
    Mob *mob, *menuMob;
    char q[0x24];
    Effect *startEffect;
    int cursor, stateFrame, fadeFrame, fadeFrames;
};

extern void *g_Sound;
extern int g_TitleResult;
int Mob_Play(Mob *, int, int, int);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
void Sound_PlayVoice(void *, int, int, int, int, int);
Effect *EffectSystem_Create(int, int);
void Save_InitNew(void);
void Title_StartFade(S *, int, int, int);
void Sound_StopVoiceById(void *, int, int);
void Sound_ReleaseSe(void *, int, int);
int Pad_IsMenuRepeat(void *, int);
void Title_PlayCursorMotion(S *, int, int);

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == 0;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

void Title_UpdateMenu(void *titleArg)
{
    S *title = (S *)titleArg;
    switch (title->step) {
    case 0: {
        Mob_Play(title->mob, -1, 1, 0);
        Mob_Play(title->menuMob, -1, 3, 0);
        title->menuMob->flags |= 1;
        int z = 0;
        title->step = 1;
        Sound_PlayVoice(g_Sound, 0, 0, z, 0, 0x7F);
        Effect *e = title->startEffect = EffectSystem_Create(0x2032348, 1);
        if (e)
            e->flags |= 0x8000;
        break;
    }
    case 1:
        title->stateFrame++;
        if (title->stateFrame == 30)
            title->step = 10;
        break;
    case 10:
        if (Hit(9) || Hit(1)) {
            Play(3, false);
            Mob_Play(title->mob, -1, 5, 0);
            title->step = 11;
        }
        break;
    case 11:
        if (title->mob->flags & 2)
            title->step = 20;
        break;
    case 20: {
        int moved = 0;
        int prev = title->cursor;
        if (Hit(9) || Hit(1)) {
            switch (prev) {
            case 0: {
                Save_InitNew();
                title->step = 50;
                Play(3, false);
                Title_StartFade(title, 0, 0xFF, 30);
                Sound_StopVoiceById(g_Sound, 0, 30);
                int bgm = title->bgm;
                Sound_ReleaseSe(g_Sound, bgm, 0x1A);
                break;
            }
            case 1:
                Play(3, false);
                title->state = 1;
                title->installState = 0;
                break;
            case 2:
                Play(3, false);
                title->state = 2;
                title->installState = 0;
                break;
            }
            g_TitleResult = title->cursor;
        } else if (Pad_IsMenuRepeat(&g_Pad, 2)) {
            if (--title->cursor < 0)
                title->cursor = 2;
            moved = 1;
        } else if (Pad_IsMenuRepeat(&g_Pad, 4)) {
            if (++title->cursor >= 3)
                title->cursor = 0;
            moved = 1;
        }
        if (moved) {
            Play(2, true);
            Title_PlayCursorMotion(title, prev, title->cursor);
        }
        break;
    }
    case 50:
        if (++title->fadeFrame == title->fadeFrames)
            title->flags |= 1;
        break;
    }
}
}
