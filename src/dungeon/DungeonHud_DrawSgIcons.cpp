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
    virtual void v0();
    virtual void v1();

    void SetPos(const Pos2W &p) { pos = p; }

    void SetColor(int c) { color.word = c; }
};

struct DungeonHud {
    char pad00[0x48];
    void *statusMob;
    char pad4C[0x14];
    Surf items[3];
};

extern "C" {
extern const char *D_08A29414;
AssetSelection SgList_GetCurrent(void);
}

extern "C" void DungeonHud_DrawSgIcons(DungeonHud *dungeonHud)
{
    AssetSelection s;
    s = SgList_GetCurrent();
    if (!s.unlocked) {
        SgEntry_Dtor((AssetSelection *)&s, 2);
        return;
    }
    if (s.cleared) {
        SgEntry_Dtor((AssetSelection *)&s, 2);
        return;
    }
    int n = s.level;
    Pos2W p(0.0f, 0.0f);
    LayoutMob_GetPartPosNamed((Mob *)dungeonHud->statusMob, (int)D_08A29414, (Vec4 *)&p);
    LayoutColor c = LayoutMob_GetPartColorNamed((Mob *)dungeonHud->statusMob, D_08A29414);

    for (int i = 0; i < sizeof(dungeonHud->items) / sizeof(dungeonHud->items[0]); i++) {
        if (i < n)
            Surface_SetResource((Surface *)&dungeonHud->items[i], 0x100015);
        else
            Surface_SetResource((Surface *)&dungeonHud->items[i], 0x100014);
        dungeonHud->items[i].SetPos(p);
        dungeonHud->items[i].SetColor(c.word);
        dungeonHud->items[i].v1();
        p.x += 13.0f;
    }
    SgEntry_Dtor((AssetSelection *)&s, 2);
}
