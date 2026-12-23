#include "game/save.h"

extern const char D_089BA0D4[1];
extern const char *Chara_GetSlot(int chapter);

const char *SgEntry_GetCharaCode(int selection)
{
    int chapter = -1;
    switch (selection) {
    case 0: chapter = 2; break;
    case 1: chapter = 3; break;
    case 2: chapter = 0x22; break;
    case 3: return D_089BA0D4;
    case 4: chapter = 0x24; break;
    case 5: chapter = 0x23; break;
    case 6:
        switch (g_Save.f38) {
        case 0x11: chapter = 0x11; break;
        case 0x12: chapter = 0x12; break;
        case 0x13: chapter = 0x13; break;
        case 0x14: chapter = 0x14; break;
        }
        break;
    case 7: chapter = 0x27; break;
    case 8: chapter = 0x28; break;
    }
    return Chara_GetSlot(chapter);
}
