#include "game/ref.h"
#include "game/addr.h"
#include "game/dispatch.h"
#include "game/sg_list_funcs.h"
#include "game/asset_selection.h"
#include "game/vec_copy.h"
#include "game/surface_funcs.h"
#include "game/sg_entry_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/mob.h"

struct Surf {
    Pos2W pos;
    char p[0x10];
    LayoutColor color;
    int f24, f28;
    char q[0x10];
    int f3C, f40;
    VTABLE
    VIRTUAL(1, void, v0, (), (void *), (self));
    VIRTUAL(2, void, v1, (), (void *), (self));

    void SetPos(const Pos2W &p) { pos = p; }

    void SetColor(int c) { color.word = c; }
};

struct DungeonHud {
    char pad00[0x48];
    REF(void) statusMob;
    char pad4C[0x14];
    Surf items[3];
};

extern "C" {
extern REF(const char) g_DungeonHudSgIconPart;
}

extern "C" void DungeonHud_DrawSgIcons(DungeonHud *dungeonHud)
{
    AssetSelection current;
    current = SgList_GetCurrent();
    if (!current.unlocked) {
        SgEntry_Dtor(&current, 2);
        return;
    }
    if (current.cleared) {
        SgEntry_Dtor(&current, 2);
        return;
    }
    int level = current.level;
    Pos2W pos(0.0f, 0.0f);
    LayoutMob_GetPartPosNamed((Mob *)dungeonHud->statusMob, (Addr)g_DungeonHudSgIconPart, (Vec4 *)&pos);
    LayoutColor partColor = LayoutMob_GetPartColorNamed((Mob *)dungeonHud->statusMob, g_DungeonHudSgIconPart);

    for (int i = 0; i < sizeof(dungeonHud->items) / sizeof(dungeonHud->items[0]); i++) {
        if (i < level)
            Surface_SetResource((Surface *)&dungeonHud->items[i], 0x100015);
        else
            Surface_SetResource((Surface *)&dungeonHud->items[i], 0x100014);
        dungeonHud->items[i].SetPos(pos);
        dungeonHud->items[i].SetColor(partColor.word);
        dungeonHud->items[i].v1();
        pos.x += 13.0f;
    }
    SgEntry_Dtor(&current, 2);
}
