#include "game/save.h"
#include "game/bg_field.h"
#include "game/dungeon_map.h"
#include "game/game_flags.h"
#include "game/bg_field_funcs.h"
#include "game/design_data_funcs.h"

extern "C" {
struct E {
    int state;
    char on;
    unsigned char instant;
    char b[2];
    float alpha;
    char c[0x1C - 0xC];
};

void BgField_ClearPartFades(BgField *bgField)
{
    struct DungeonMap *x;
    if (!(g_GameState.flags & GAME_DUNGEON))
        return;
    if (!(x = (DungeonMap *)bgField->map))
        return;
    {
        struct E *e = (E *)x->entries;
        int i, n = DesignData_GetPartCount((DesignData *)x->design);
        for (i = 0; i < n; i++) {
            e[i].state = 0;
            e[i].instant = 0;
            e[i].alpha = 0.0f;
        }
    }
}
}
