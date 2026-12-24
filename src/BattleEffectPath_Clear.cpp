#include "game/battle_effect_paths.h"
#include "game/battle_effect_path_funcs.h"
#include "game/libc_funcs.h"

void *BattleEffectPath_Clear(BattleEffectPath *entry)
{
    memset(entry->name, 0, sizeof(entry->name));
    return memset(entry->path, 0, sizeof(entry->path));
}
