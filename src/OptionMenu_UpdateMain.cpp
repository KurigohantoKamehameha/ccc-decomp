#include "game/save.h"
#include "game/layout.h"
extern "C" {
typedef unsigned char T;
struct Opt { int f0; unsigned char f4; char p5[3]; int f8; int fC; unsigned char f10; char p11[3]; int f14; unsigned char f18; };
struct S { char p[0xB0]; Layout l1; char pad110[0x74C]; char seq[0x18]; Opt opt; int cursor, helpChars; char q[0x24]; SaveConfig def; SaveConfig cur; };
extern const char OptionMenu_UpdateClose_method[1];
int MenuInput_IsCrossPressed(unsigned char); int MenuInput_IsSquarePressed(unsigned char); void OptionMenu_SetState(void *, const char *, int); void OptionMenu_ApplyVolume(S *, SaveConfig *); void OptionConfig_Set(Opt *, int, int, int, int, int, int, int); SaveConfig OptionConfig_ToSaveConfig(Opt *); int MenuInput_SelectUpDown(int *, int, int, T); int MenuInput_SelectLeftRight(int *, int, int, T, T); int MenuInput_SelectLeftRightRepeat(int *, int, int, T); int MenuInput_IsLeftPressed(unsigned char); int MenuInput_IsRightPressed(unsigned char); int MenuInput_IsCirclePressed(int); void Layout_PlayMotion(Layout *, int, int, int); void Se_Play(int); void OptionMenu_SetStageParts(S *);
}
inline void Toggle(S *s, unsigned char &v)
{
    if (MenuInput_IsLeftPressed(1)) {
        Layout_PlayMotion(&s->l1, 0, 1, 0);
        v = !v;
    } else if (MenuInput_IsRightPressed(1)) {
        Layout_PlayMotion(&s->l1, 1, 1, 0);
        v = !v;
    }
}
inline void Pick(S *s, int *v, int n)
{
    int r = MenuInput_SelectLeftRight(v, n, 0, 1, 1);
    if (r == 3) {
        Layout_PlayMotion(&s->l1, 0, 1, 0);
        s->helpChars = 0;
    } else if (r == 4) {
        Layout_PlayMotion(&s->l1, 1, 1, 0);
        s->helpChars = 0;
    }
}
extern "C" void OptionMenu_UpdateMain(S *s)
{
    if (MenuInput_IsCrossPressed(1)) {
        OptionMenu_SetState(s->seq, OptionMenu_UpdateClose_method, 0);
        OptionMenu_ApplyVolume(s, &s->cur);
    } else if (MenuInput_IsSquarePressed(1)) {
        Opt *o = &s->opt;
        OptionConfig_Set(o, s->def.messageSpeed, s->def.voiceEnabled, s->def.bgmVolume, s->def.voiceVolume, s->def.cameraReversed, s->def.difficulty, s->def.useSavedData);
        {
            SaveConfig c;
            c = OptionConfig_ToSaveConfig(&s->opt);
            OptionMenu_ApplyVolume(s, &c);
        }
    } else {
        int old = s->cursor;
        if (MenuInput_SelectUpDown(&s->cursor, 7, 0, 1) && old != s->cursor) s->helpChars = 0;
        Opt *o;
        int prev;
        switch (s->cursor) {
        case 0:
            Pick(s, &s->opt.f0, 3);
            break;
        case 1:
            Toggle(s, s->opt.f4);
            break;
        case 2: {
            prev = s->opt.f8;
            int r = MenuInput_SelectLeftRightRepeat(&s->opt.f8, 10, 0, 0);
            if (prev != s->opt.f8) {
                if (r == 3) {
                    Se_Play(10);
                    Layout_PlayMotion(&s->l1, 0, 1, 0);
                } else if (r == 4) {
                    Se_Play(9);
                    Layout_PlayMotion(&s->l1, 1, 1, 0);
                }
                {
            SaveConfig c;
            c = OptionConfig_ToSaveConfig(&s->opt);
            OptionMenu_ApplyVolume(s, &c);
        }
            }
            break;
        }
        case 3: {
                        prev = s->opt.fC;
            int r = MenuInput_SelectLeftRightRepeat(&s->opt.fC, 10, 0, 0);
            if (prev != s->opt.fC) {
                int up = 0, down = 0;
                if (r == 3) {
                    down = 1;
                    Layout_PlayMotion(&s->l1, 0, 1, 0);
                } else if (r == 4) {
                    up = 1;
                    Layout_PlayMotion(&s->l1, 1, 1, 0);
                }
                {
            SaveConfig c;
            c = OptionConfig_ToSaveConfig(&s->opt);
            OptionMenu_ApplyVolume(s, &c);
        }
                if (up == 1) Se_Play(9);
                if (down == 1) Se_Play(10);
            }
            break;
        }
        case 4:
            Toggle(s, s->opt.f10);
            break;
        case 5:
            Pick(s, &s->opt.f14, 2);
            break;
        case 6:
            Toggle(s, s->opt.f18);
            break;
        case 7:
            if (MenuInput_IsCirclePressed(-1)) {
                {
            SaveConfig c;
            g_Save.config = OptionConfig_ToSaveConfig(&s->opt);
            c = OptionConfig_ToSaveConfig(&s->opt);
            OptionMenu_ApplyVolume(s, &c);
        }
                OptionMenu_SetState(s->seq, OptionMenu_UpdateClose_method, 0);
                Se_Play(4);
            }
            break;
        }
    }
    OptionMenu_SetStageParts(s);
}
