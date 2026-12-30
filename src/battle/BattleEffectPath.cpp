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

int BattleEffectPath_Set(BattleEffectPath *entry, const char *name, const char *ext)
{
    if (name && ext) {
        unsigned int nameLength = strlen(name);
        unsigned int extLength = strlen(ext);
        int fits = nameLength < 64;
        unsigned int length = extLength + nameLength;
        if (fits && length < 64) {
            BattleEffectPath_Clear(entry);
            memcpy(entry->name, name, nameLength);
            memcpy(entry->path, name, nameLength);
            memcpy(entry->path + nameLength, ext, extLength);
            return 1;
        }
    }
    return 0;
}
