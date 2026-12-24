#include "game/save.h"
#include "game/flag_funcs.h"
#include "game/sg_entry_funcs.h"
#include "game/chara_ids.h"
#include "game/story_flags.h"

extern "C" {
int SgEntry_IsUnlocked(int k)
{
    switch (k) {
    case 0:
        return Flag_Get(FLAG_SG_OPEN_RIN) != 0;
    case 1:
        return Flag_Get(FLAG_SG_OPEN_RANI) != 0;
    case 2:
        return Flag_Get(FLAG_SG_OPEN_PASSIONLIP) != 0;
    case 3:
        return Flag_Get(FLAG_SG_OPEN_JINAKO) != 0;
    case 4:
        return Flag_Get(FLAG_SG_OPEN_ELIZABETH) != 0;
    case 5:
        return Flag_Get(FLAG_SG_OPEN_MELTLILITH) != 0;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            return Flag_Get(FLAG_SG_OPEN_SABER) != 0;
        case CHARA_ARCHER:
            return Flag_Get(FLAG_SG_OPEN_ARCHER) != 0;
        case CHARA_CASTER:
            return Flag_Get(FLAG_SG_OPEN_CASTER) != 0;
        case CHARA_GILGAMESH:
            return Flag_Get(FLAG_SG_OPEN_GILGAMESH) != 0;
        }
    case 7:
        return Flag_Get(FLAG_SG_OPEN_BB) != 0;
    case 8:
        return Flag_Get(FLAG_SG_OPEN_KIARA) != 0;
    }
    return 0;
}
}
