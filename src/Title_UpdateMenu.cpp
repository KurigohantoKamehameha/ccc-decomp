extern "C" {
#include "game/pad.h"
struct Eff { char p[0x90]; short flags; };
struct Mob { int flags; void *f4; };
struct S { char p[0x48]; int f48, f4C, f50, f54, f58, f5C; Mob *f60, *f64; char q[0x24]; Eff *f8C; int f90, f94, f98, f9C; };
extern void *g_Sound; extern int g_TitleResult;
int Mob_Play(Mob *, int, int, int); void Sound_PlaySeIndex(void *, int, bool, int, int, int); void Sound_PlayVoice(void *, int, int, int, int, int); Eff *EffectSystem_Create(int, int);
void Save_InitNew(void); void Title_StartFade(S *, int, int, int); void Sound_StopVoiceById(void *, int, int); void Sound_ReleaseSe(void *, int, int); int Pad_IsMenuRepeat(void *, int); void Title_PlayCursorMotion(S *, int, int);
inline bool Hit(int i) { return g_Pad.btn[i].pressed == 0; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
void Title_UpdateMenu(S *s)
{
    switch (s->f4C) {
    case 0: {
        Mob_Play(s->f60, -1, 1, 0);
        Mob_Play(s->f64, -1, 3, 0);
        s->f64->flags |= 1;
        int z = 0;
        s->f4C = 1;
        Sound_PlayVoice(g_Sound, 0, 0, z, 0, 0x7F);
        Eff *e = s->f8C = EffectSystem_Create(0x2032348, 1);
        if (e) e->flags |= 0x8000;
        break;
    }
    case 1:
        s->f94++; if (s->f94 == 30) s->f4C = 10;
        break;
    case 10:
        if (Hit(9) || Hit(1)) {
            Play(3, false);
            Mob_Play(s->f60, -1, 5, 0);
            s->f4C = 11;
        }
        break;
    case 11:
        if (s->f60->flags & 2) s->f4C = 20;
        break;
    case 20: {
        int moved = 0;
        int prev = s->f90;
        if (Hit(9) || Hit(1)) {
            switch (prev) {
            case 0: {
                Save_InitNew();
                s->f4C = 50;
                Play(3, false);
                Title_StartFade(s, 0, 0xFF, 30);
                Sound_StopVoiceById(g_Sound, 0, 30);
                int bgm = s->f5C;
                Sound_ReleaseSe(g_Sound, bgm, 0x1A);
                break;
            }
            case 1:
                Play(3, false);
                s->f48 = 1;
                s->f50 = 0;
                break;
            case 2:
                Play(3, false);
                s->f48 = 2;
                s->f50 = 0;
                break;
            }
            g_TitleResult = s->f90;
        } else if (Pad_IsMenuRepeat(&g_Pad, 2)) {
            if (--s->f90 < 0) s->f90 = 2;
            moved = 1;
        } else if (Pad_IsMenuRepeat(&g_Pad, 4)) {
            if (++s->f90 >= 3) s->f90 = 0;
            moved = 1;
        }
        if (moved) {
            Play(2, true);
            Title_PlayCursorMotion(s, prev, s->f90);
        }
        break;
    }
    case 50:
        if (++s->f98 == s->f9C) s->f54 |= 1;
        break;
    }
}
}
