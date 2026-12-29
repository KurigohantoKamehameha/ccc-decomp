#include "game/screen_state.h"
#include "game/save.h"
#include "game/layout.h"
#include "game/option_menu.h"
#include "game/se_funcs.h"
#include "game/layout_funcs.h"
#include "game/option_menu_funcs.h"
extern "C" {
typedef unsigned char T;

extern const ScreenStateFunc OptionMenu_UpdateClose_method;
int MenuInput_IsCrossPressed(unsigned char);
int MenuInput_IsSquarePressed(unsigned char);
void OptionConfig_Set(OptionConfig *, int, int, int, int, int, int, int);
SaveConfig OptionConfig_ToSaveConfig(OptionConfig *);
int MenuInput_SelectUpDown(int *, int, int, unsigned char);
int MenuInput_SelectLeftRight(int *, int, int, unsigned char, unsigned char);
int MenuInput_SelectLeftRightRepeat(int *, int, int, unsigned char);
int MenuInput_IsLeftPressed(int);
int MenuInput_IsRightPressed(int);
bool MenuInput_IsCirclePressed(int);
}

inline void Toggle(OptionMenu *optionMenu, unsigned char &v)
{
    if (MenuInput_IsLeftPressed(1)) {
        Layout_PlayMotion(&optionMenu->layoutB0, 0, 1, 0);
        v = !v;
    } else if (MenuInput_IsRightPressed(1)) {
        Layout_PlayMotion(&optionMenu->layoutB0, 1, 1, 0);
        v = !v;
    }
}

inline void Pick(OptionMenu *optionMenu, int *v, int n)
{
    int r = MenuInput_SelectLeftRight(v, n, 0, 1, 1);
    if (r == 3) {
        Layout_PlayMotion(&optionMenu->layoutB0, 0, 1, 0);
        optionMenu->helpChars = 0;
    } else if (r == 4) {
        Layout_PlayMotion(&optionMenu->layoutB0, 1, 1, 0);
        optionMenu->helpChars = 0;
    }
}

void OptionMenu_UpdateMain(OptionMenu *optionMenu)
{
    if (MenuInput_IsCrossPressed(1)) {
        OptionMenu_SetState(&optionMenu->state, OptionMenu_UpdateClose_method, 0);
        OptionMenu_ApplyVolume(optionMenu, &optionMenu->current);
    } else if (MenuInput_IsSquarePressed(1)) {
        OptionConfig *optionConfig = &optionMenu->config;
        OptionConfig_Set(optionConfig, optionMenu->defaults.messageSpeed, optionMenu->defaults.voiceEnabled,
            optionMenu->defaults.bgmVolume, optionMenu->defaults.voiceVolume, optionMenu->defaults.cameraReversed,
            optionMenu->defaults.difficulty, optionMenu->defaults.useSavedData);
        {
            SaveConfig c;
            c = OptionConfig_ToSaveConfig(&optionMenu->config);
            OptionMenu_ApplyVolume(optionMenu, &c);
        }
    } else {
        int old = optionMenu->cursor;
        if (MenuInput_SelectUpDown(&optionMenu->cursor, 7, 0, 1) && old != optionMenu->cursor)
            optionMenu->helpChars = 0;
        OptionConfig *optionConfig;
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
                OptionMenu_SetState(&optionMenu->state, OptionMenu_UpdateClose_method, 0);
                Se_Play(4);
            }
            break;
        }
    }
    OptionMenu_SetStageParts(optionMenu);
}
