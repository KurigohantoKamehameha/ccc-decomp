#include "game/save.h"
#include "game/sg_entry_funcs.h"
#include "game/chara_ids.h"

extern "C" {
extern const char s_zin_2[1];
extern const char *Chara_GetSlot(int chapter);

const char *SgEntry_GetCharaCode(int selection)
{
    int chapter = -1;
    switch (selection) {
    case 0:
        chapter = 2;
        break;
    case 1:
        chapter = 3;
        break;
    case 2:
        chapter = 0x22;
        break;
    case 3:
        return s_zin_2;
    case 4:
        chapter = 0x24;
        break;
    case 5:
        chapter = 0x23;
        break;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            chapter = 0x11;
            break;
        case CHARA_ARCHER:
            chapter = 0x12;
            break;
        case CHARA_CASTER:
            chapter = 0x13;
            break;
        case CHARA_GILGAMESH:
            chapter = 0x14;
            break;
        }
        break;
    case 7:
        chapter = 0x27;
        break;
    case 8:
        chapter = 0x28;
        break;
    }
    return Chara_GetSlot(chapter);
}
}
