#include "game/asset_selection.h"
#include "game/chara_ids.h"
#include "game/flag_funcs.h"
#include "game/mem_funcs.h"
#include "game/save.h"
#include "game/sg_entry_funcs.h"
#include "game/story_flags.h"

extern "C" {
extern const char *Chara_GetSlot(int chapter);
extern int g_SgFlag71Entries[1];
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
extern const char s_zin_2[1];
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

void SgEntry_Get(AssetSelection *out, int id)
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
    *out = data;
}

#define false 0

unsigned char SgEntry_IsCleared(unsigned int param_1)
{
    int iVar1;

    switch (param_1) {
    case 0:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_RIN);
        return iVar1 != 0;
    case 1:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_RANI);
        return iVar1 != 0;
    case 2:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_PASSIONLIP);
        return iVar1 != 0;
    case 3:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_JINAKO);
        return iVar1 != 0;
    case 4:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_ELIZABETH);
        return iVar1 != 0;
    case 5:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_MELTLILITH);
        return iVar1 != 0;
    case 6:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_SERVANT);
        return iVar1 != 0;
    case 7:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_BB);
        return iVar1 != 0;
    case 8:
        iVar1 = Flag_Get(FLAG_SG_CLEARED_KIARA);
        return iVar1 != 0;
    default:
        return false;
    }
}

int SgEntry_GetTexBank(AssetSelection *entry)
{
    int index = entry->level;
    unsigned int resourceId = -1;

    if (index >= 0 && index < 4) {
        switch (entry->group) {
        case 0:
            resourceId = 0x28A;
            break;
        case 1:
            resourceId = 0x286;
            break;
        case 2:
            resourceId = 0x282;
            break;
        case 3:
            resourceId = 0x28E;
            break;
        case 4:
            resourceId = 0x276;
            break;
        case 5:
            resourceId = 0x27E;
            break;
        case 7:
            resourceId = 0x27A;
            break;
        }
        if (resourceId != -1)
            return resourceId + index;
    }
    return resourceId;
}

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

int SgEntry_GetNameImage(int id)
{
    switch (id) {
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

unsigned int SgEntry_ToIndex(unsigned int param_1)
{
    switch (param_1) {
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

int SgEntry_GetVariant(int id)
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

int SgEntry_IsUnlockedByFlag71(int k)
{
    for (unsigned i = 0; i < 6; i++)
        if (k == g_SgFlag71Entries[i])
            return 1;
    return 0;
}

const int *SgEntry_GetLevelFlags(int id)
{
    const int *none = 0;
    switch (id) {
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
        none = g_SgLevelFlags7;
        break;
    }
    return none;
}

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
