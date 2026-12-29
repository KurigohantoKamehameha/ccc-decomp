#include "game/field_map_funcs.h"
#include "game/battle_effect_paths.h"
#include "game/field_map.h"
#include "game/battle_effect_loader_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void BattleEffectLoader_RestoreFieldBloom(BattleEffectLoader *loader, int slot, int unused)
{
    if (slot >= 0 && slot < 3) {
        FieldMap *field = loader->fields[slot];
        if (field)
            FieldMap_RestoreBloom(field);
    }
}

#ifdef __cplusplus
}
#endif
