#include "game/field_asset_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/prop_table_funcs.h"
#include "game/prop_table_globals.h"

struct FL {
    unsigned f;
};

struct T {
    struct FL *fl;
    char pad[0x6C];
    char m[4];
};

void FieldAsset_ApplyPropColors(DungeonMap *dungeonMap)
{
    for (int i = 0; i < g_PropCount; i++) {
        struct T *t = (T *)PropTable_Get(i);
        if (t && (t->fl->f & 0x1000))
            PaletteAnim_Apply((PaletteAnim *)t->m);
    }
}
