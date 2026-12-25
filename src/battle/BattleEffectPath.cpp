#include "game/battle_effect_path_funcs.h"
#include "game/battle_effect_paths.h"
#include "game/libc_funcs.h"

BattleEffectPath *BattleEffectPath_Ctor(BattleEffectPath *entry)
{
    BattleEffectPath_Clear(entry);
    return entry;
}

void BattleEffectPath_Clear(BattleEffectPath *entry)
{
    memset(entry->name, 0, sizeof(entry->name));
    memset(entry->path, 0, sizeof(entry->path));
}

int BattleEffectPath_Set(BattleEffectPath *entry, int arg1, int arg2)
{
    int temp_a1;
    unsigned int temp_a0;
    unsigned int temp_s3;
    unsigned int temp_s4;

    if ((arg1 != 0) && (arg2 != 0)) {
        temp_s4 = strlen((const char *)arg1);
        temp_s3 = strlen((const char *)arg2);
        temp_a1 = temp_s4 < 0x40U;
        temp_a0 = temp_s3 + temp_s4;
        if ((temp_a1 != 0) && (temp_a0 < 0x40U)) {
            BattleEffectPath_Clear(entry);
            memcpy(entry, (const void *)arg1, temp_s4);
            memcpy((void *)(((int)entry) + 0x40), (const void *)arg1, temp_s4);
            memcpy((void *)(((int)entry) + temp_s4 + 0x40), (const void *)arg2, temp_s3);
            return 1;
        }
    }
    return 0;
}
