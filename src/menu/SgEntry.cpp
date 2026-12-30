#include "game/unsized.h"
#include "game/asset_selection.h"
#include "game/chara_ids.h"
#include "game/chara_funcs.h"
#include "game/flag_funcs.h"
#include "game/mem_funcs.h"
#include "game/save.h"
#include "game/sg_entry_funcs.h"
#include "game/story_flags.h"

extern "C" {
extern int g_SgFlag71Entries[UNSIZED];
extern const int g_SgLevelFlags0[3];
extern const int g_SgLevelFlags1[3];
extern const int g_SgLevelFlags2[3];
extern const int g_SgLevelFlags3[3];
extern const int g_SgLevelFlags4[3];
extern const int g_SgLevelFlags5[3];
extern const int g_SgLevelFlags6[3];
extern const int g_SgLevelFlags7[3];
extern const int g_SgLevelFlags8[3];
extern const int g_SgLevelFlags9[3];
extern const int g_SgLevelFlags10[3];
extern const int g_SgLevelFlags11[3];
extern const char s_zin_2[UNSIZED];
}

AssetSelection *SgEntry_Ctor(AssetSelection *selection)
{
    selection->group = -1;
    selection->level = 0;
    selection->value = 0;
    selection->unlocked = 0;
    selection->cleared = 0;
    return selection;
}

void SgEntry_Dtor(AssetSelection *assetSelection, int flag)
{
    if (assetSelection && (flag & 1))
        Mem_Free(assetSelection);
}

AssetSelection SgEntry_Get(int id)
{
    int i = 0;
    AssetSelection data;
    SgEntry_Ctor(&data);
    const int *flags = SgEntry_GetLevelFlags(id);
    int value = (id * 2);
    int aqcount = 0;
    int aOffset = value + id;
    if (flags) {
        for (i = 0; i < 3; ++flags) {
            if (Flag_Get(*flags))
                ++aqcount;
            ++i;
        }
    }
    if (data.group == 8)
        aOffset -= 3;
    else
        aOffset += aqcount;
    data.unlocked = SgEntry_IsUnlocked(id);
    data.cleared = SgEntry_IsCleared(id);
    data.group = id;
    data.level = aqcount;
    data.value -= aOffset;
    return data;
}

bool SgEntry_IsCleared(unsigned int id)
{
    switch (id) {
    case 0:
        return Flag_Get(FLAG_SG_CLEARED_RIN) != 0;
    case 1:
        return Flag_Get(FLAG_SG_CLEARED_RANI) != 0;
    case 2:
        return Flag_Get(FLAG_SG_CLEARED_PASSIONLIP) != 0;
    case 3:
        return Flag_Get(FLAG_SG_CLEARED_JINAKO) != 0;
    case 4:
        return Flag_Get(FLAG_SG_CLEARED_ELIZABETH) != 0;
    case 5:
        return Flag_Get(FLAG_SG_CLEARED_MELTLILITH) != 0;
    case 6:
        return Flag_Get(FLAG_SG_CLEARED_SERVANT) != 0;
    case 7:
        return Flag_Get(FLAG_SG_CLEARED_BB) != 0;
    case 8:
        return Flag_Get(FLAG_SG_CLEARED_KIARA) != 0;
    default:
        return false;
    }
}

int SgEntry_GetTexBank(AssetSelection *entry)
{
    int level = entry->level;
    unsigned int bank = -1;

    if (level >= 0 && level < 4) {
        switch (entry->group) {
        case 0:
            bank = 0x28A;
            break;
        case 1:
            bank = 0x286;
            break;
        case 2:
            bank = 0x282;
            break;
        case 3:
            bank = 0x28E;
            break;
        case 4:
            bank = 0x276;
            break;
        case 5:
            bank = 0x27E;
            break;
        case 7:
            bank = 0x27A;
            break;
        }
        if (bank != -1)
            return bank + level;
    }
    return bank;
}

const char *SgEntry_GetCharaCode(int entry)
{
    int charaId = -1;
    switch (entry) {
    case 0:
        charaId = CHARA_RIN;
        break;
    case 1:
        charaId = CHARA_RANI;
        break;
    case 2:
        charaId = CHARA_PASSIONLIP;
        break;
    case 3:
        return s_zin_2;
    case 4:
        charaId = CHARA_ELIZABETH;
        break;
    case 5:
        charaId = CHARA_MELTLILITH;
        break;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            charaId = CHARA_SABER;
            break;
        case CHARA_ARCHER:
            charaId = CHARA_ARCHER;
            break;
        case CHARA_CASTER:
            charaId = CHARA_CASTER;
            break;
        case CHARA_GILGAMESH:
            charaId = CHARA_GILGAMESH;
            break;
        }
        break;
    case 7:
        charaId = CHARA_BB;
        break;
    case 8:
        charaId = CHARA_KIARA;
        break;
    }
    return Chara_GetName(charaId);
}

int SgEntry_GetNameImage(int entry)
{
    switch (entry) {
    case 0:
        return 0x2580018;
    case 1:
        return 0x2580016;
    case 2:
        return 0x2580014;
    case 3:
        return 0x258001C;
    case 4:
        return 0x2580006;
    case 5:
        return 0x2580010;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            return 0x2580012;
        case CHARA_ARCHER:
            return 0x2580008;
        case CHARA_CASTER:
            return 0x258001A;
        case CHARA_GILGAMESH:
            return 0x258000A;
        }
        break;
    case 7:
        return 0x258000E;
    case 8:
        return 0x258000C;
    }
    return 0x2580001;
}

unsigned int SgEntry_ToIndex(unsigned int id)
{
    switch (id) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    default:
        return 9;
    }
}

int SgEntry_GetVariant(int entry)
{
    switch (entry) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            return 8;
        case CHARA_ARCHER:
            return 9;
        case CHARA_CASTER:
            return 10;
        case CHARA_GILGAMESH:
            return 11;
        }
        break;
    case 7:
        return 6;
    case 8:
        return 7;
    }
    return 12;
}

int SgEntry_IsUnlockedByFlag71(int entry)
{
    for (unsigned i = 0; i < 6; i++)
        if (entry == g_SgFlag71Entries[i])
            return 1;
    return 0;
}

const int *SgEntry_GetLevelFlags(int entry)
{
    const int *flags = 0;
    switch (entry) {
    case 0:
        return g_SgLevelFlags0;
    case 1:
        return g_SgLevelFlags1;
    case 2:
        return g_SgLevelFlags2;
    case 3:
        return g_SgLevelFlags3;
    case 4:
        return g_SgLevelFlags4;
    case 5:
        return g_SgLevelFlags5;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            return g_SgLevelFlags8;
        case CHARA_ARCHER:
            return g_SgLevelFlags9;
        case CHARA_CASTER:
            return g_SgLevelFlags10;
        case CHARA_GILGAMESH:
            return g_SgLevelFlags11;
        }
        break;
    case 7:
        return g_SgLevelFlags6;
    case 8:
        flags = g_SgLevelFlags7;
        break;
    }
    return flags;
}

bool SgEntry_IsUnlocked(int entry)
{
    switch (entry) {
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
