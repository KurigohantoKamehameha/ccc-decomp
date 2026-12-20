#include "game/battle_effect_paths.h"

extern "C" void *memset(void *, int, unsigned);

extern "C" void *BattleEffectPath_Clear(BattleEffectPath *entry)
{
    memset(entry->name, 0, sizeof(entry->name));
    return memset(entry->path, 0, sizeof(entry->path));
}
