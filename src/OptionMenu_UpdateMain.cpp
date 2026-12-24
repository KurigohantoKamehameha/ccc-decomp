#include "game/save.h"
#include "game/layout.h"
#include "game/option_menu.h"
extern "C" {
typedef unsigned char T;

extern const char OptionMenu_UpdateClose_method[1];
int MenuInput_IsCrossPressed(unsigned char);
int MenuInput_IsSquarePressed(unsigned char);
void OptionMenu_SetState(void *, const char *, int);
void OptionMenu_ApplyVolume(OptionMenu *, SaveConfig *);
void OptionConfig_Set(OptionConfig *, int, int, int, int, int, int, int);
SaveConfig OptionConfig_ToSaveConfig(OptionConfig *);
int MenuInput_SelectUpDown(int *, int, int, T);
int MenuInput_SelectLeftRight(int *, int, int, T, T);
int MenuInput_SelectLeftRightRepeat(int *, int, int, T);
int MenuInput_IsLeftPressed(unsigned char);
int MenuInput_IsRightPressed(unsigned char);
int MenuInput_IsCirclePressed(int);
void Layout_PlayMotion(Layout *, int, int, int);
void Se_Play(int);
void OptionMenu_SetStageParts(OptionMenu *);
}

inline void Toggle(OptionMenu *s, unsigned char &v)
{
    if (MenuInput_IsLeftPressed(1)) {
        Layout_PlayMotion(&s->layoutB0, 0, 1, 0);
        v = !v;
    } else if (MenuInput_IsRightPressed(1)) {
        Layout_PlayMotion(&s->layoutB0, 1, 1, 0);
        v = !v;
    }
}

inline void Pick(OptionMenu *s, int *v, int n)
{
    int r = MenuInput_SelectLeftRight(v, n, 0, 1, 1);
    if (r == 3) {
        Layout_PlayMotion(&s->layoutB0, 0, 1, 0);
        s->helpChars = 0;
    } else if (r == 4) {
        Layout_PlayMotion(&s->layoutB0, 1, 1, 0);
        s->helpChars = 0;
    }
}

extern "C" void OptionMenu_UpdateMain(OptionMenu *optionMenu)
{
    if (MenuInput_IsCrossPressed(1)) {
        OptionMenu_SetState(((char *)&optionMenu->state), OptionMenu_UpdateClose_method, 0);
        OptionMenu_ApplyVolume(optionMenu, &optionMenu->current);
    } else if (MenuInput_IsSquarePressed(1)) {
        OptionConfig *o = &optionMenu->config;
        OptionConfig_Set(o, optionMenu->defaults.messageSpeed, optionMenu->defaults.voiceEnabled, optionMenu->defaults.bgmVolume,
            optionMenu->defaults.voiceVolume, optionMenu->defaults.cameraReversed, optionMenu->defaults.difficulty, optionMenu->defaults.useSavedData);
        {
            SaveConfig c;
            c = OptionConfig_ToSaveConfig(&optionMenu->config);
            OptionMenu_ApplyVolume(optionMenu, &c);
        }
    } else {
        int old = optionMenu->cursor;
        if (MenuInput_SelectUpDown(&optionMenu->cursor, 7, 0, 1) && old != optionMenu->cursor)
            optionMenu->helpChars = 0;
        OptionConfig *o;
        int prev;
        switch (optionMenu->cursor) {
        case 0:
            Pick(optionMenu, &optionMenu->config.messageSpeed, 3);
            break;
        case 1:
            Toggle(optionMenu, optionMenu->config.voiceEnabled);
            break;
        case 2: {
            prev = optionMenu->config.bgmVolume;
            int r = MenuInput_SelectLeftRightRepeat(&optionMenu->config.bgmVolume, 10, 0, 0);
            if (prev != optionMenu->config.bgmVolume) {
                if (r == 3) {
                    Se_Play(10);
                    Layout_PlayMotion(&optionMenu->layoutB0, 0, 1, 0);
                } else if (r == 4) {
                    Se_Play(9);
                    Layout_PlayMotion(&optionMenu->layoutB0, 1, 1, 0);
                }
                {
                    SaveConfig c;
                    c = OptionConfig_ToSaveConfig(&optionMenu->config);
                    OptionMenu_ApplyVolume(optionMenu, &c);
                }
            }
            break;
        }
        case 3: {
            prev = optionMenu->config.voiceVolume;
            int r = MenuInput_SelectLeftRightRepeat(&optionMenu->config.voiceVolume, 10, 0, 0);
            if (prev != optionMenu->config.voiceVolume) {
                int up = 0, down = 0;
                if (r == 3) {
                    down = 1;
                    Layout_PlayMotion(&optionMenu->layoutB0, 0, 1, 0);
                } else if (r == 4) {
                    up = 1;
                    Layout_PlayMotion(&optionMenu->layoutB0, 1, 1, 0);
                }
                {
                    SaveConfig c;
                    c = OptionConfig_ToSaveConfig(&optionMenu->config);
                    OptionMenu_ApplyVolume(optionMenu, &c);
                }
                if (up == 1)
                    Se_Play(9);
                if (down == 1)
                    Se_Play(10);
            }
            break;
        }
        case 4:
            Toggle(optionMenu, optionMenu->config.cameraReversed);
            break;
        case 5:
            Pick(optionMenu, &optionMenu->config.difficulty, 2);
            break;
        case 6:
            Toggle(optionMenu, optionMenu->config.useSavedData);
            break;
        case 7:
            if (MenuInput_IsCirclePressed(-1)) {
                {
                    SaveConfig c;
                    g_Save.config = OptionConfig_ToSaveConfig(&optionMenu->config);
                    c = OptionConfig_ToSaveConfig(&optionMenu->config);
                    OptionMenu_ApplyVolume(optionMenu, &c);
                }
                OptionMenu_SetState(((char *)&optionMenu->state), OptionMenu_UpdateClose_method, 0);
                Se_Play(4);
            }
            break;
        }
    }
    OptionMenu_SetStageParts(optionMenu);
}
