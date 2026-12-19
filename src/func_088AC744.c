#include "game/save.h"

typedef struct {
    char pad00[0xDC4];
    int selection;
} VoiceMenu;

extern int Flag_Get(int);
extern int Flag_Set(int, int);
extern void *g_Sound;
extern void Sound_PlayVoice(void *, int, int, int, void *, int);

void func_088AC744(VoiceMenu *menu)
{
    int voice = -1;
    switch (menu->selection) {
    case 1:
        if (!Flag_Get(105)) {
            Flag_Set(105, 1);
            voice = g_Save.f24 == 20 ? 0x2A51 : 0x2A49;
        }
        break;
    case 2:
        if (!Flag_Get(106)) {
            Flag_Set(106, 1);
            voice = g_Save.f24 == 20 ? 0x2A52 : 0x2A4A;
        }
        break;
    case 3:
        if (!Flag_Get(107)) {
            Flag_Set(107, 1);
            voice = g_Save.f24 == 20 ? 0x2A53 : 0x2A4B;
        }
        break;
    case 4:
        if (!Flag_Get(108)) {
            Flag_Set(108, 1);
            voice = g_Save.f24 == 20 ? 0x2A54 : 0x2A4C;
        }
        break;
    case 5:
        if (!Flag_Get(109)) {
            Flag_Set(109, 1);
            voice = g_Save.f24 == 20 ? 0x2A55 : 0x2A4D;
        }
        break;
    case 6:
        if (!Flag_Get(110)) {
            Flag_Set(110, 1);
            voice = g_Save.f24 == 20 ? 0x2A56 : (g_Save.f8 == 0 ? 0x2A4E : 0x2A4F);
        }
        break;
    case 7:
        if (!Flag_Get(0x58B)) return;
        if (!Flag_Get(111)) {
            Flag_Set(111, 1);
            voice = g_Save.f24 == 20 ? 0x2A57 : 0x2A50;
        }
        break;
    }
    if (voice < 0) {
        voice = 0x2A58;
        Flag_Set(105, 0);
        Flag_Set(106, 0);
        Flag_Set(107, 0);
        Flag_Set(108, 0);
        Flag_Set(109, 0);
        Flag_Set(110, 0);
        Flag_Set(111, 0);
    }
    int delay = 0;
    Sound_PlayVoice(g_Sound, voice, 1, delay, 0, 127);
}
