#include "game/asset_selection.h"
#include "game/save.h"
#include "game/dungeon_hud.h"
struct Layout { int f0; void *f4; };

extern "C" {
extern char D_089BBD48[];
int LayoutMob_FindPart(Layout *, const char *);
AssetSelection func_088A3E14(void);
void LayoutMob_ShowPart(Layout *, int, unsigned char);
void Mob_Draw(void *, int, float, float);
void DungeonHud_DrawCounters(DungeonHud *);
void func_088A3D44(AssetSelection *, int);
void DungeonLog_Draw(DungeonHud *);
void DungeonHud_DrawMessage(DungeonHud *);
bool Event_IsActive();
void DungeonHud_DrawOverlay(DungeonHud *);
void DungeonHud_DrawMinimap(DungeonHud *);
void DungeonHud_DrawFloorNumber(DungeonHud *);
void DungeonHud_DrawSgIcons(DungeonHud *);

void DungeonHud_Draw(DungeonHud *m)
{
    if (!(g_GameState.flags & 0x10))
        return;
    if (!(m->flags & 1))
        return;
    if (m->flags & 0x20)
        return;
    if (!(m->flags & 4)) {
        int idx = LayoutMob_FindPart(((Layout *)m->layout), D_089BBD48);
        AssetSelection sel;
        sel = func_088A3E14();
        LayoutMob_ShowPart(((Layout *)m->layout), idx, sel.valid);
        Mob_Draw(((Layout *)m->layout)->f4, 0, 0.0f, 0.0f);
        DungeonHud_DrawCounters(m);
        func_088A3D44(&sel, 2);
    }
    if (!(m->flags & 0x10)) {
        DungeonLog_Draw(m);
        DungeonHud_DrawMessage(m);
    }
    if (m->flags & 4)
        return;
    if (m->flags & 8) {
        if (!Event_IsActive() && !(m->flags & 2))
            DungeonHud_DrawOverlay(m);
    } else if (!(m->flags & 2)) {
        DungeonHud_DrawMinimap(m);
    }
    DungeonHud_DrawFloorNumber(m);
    DungeonHud_DrawSgIcons(m);
}
}
