#include "game/asset_selection.h"
#include "game/save.h"
#include "game/dungeon_hud.h"
#include "game/mob.h"
#include "game/game_flags.h"
extern "C" {
extern char D_089BBD48[];
int LayoutMob_FindPart(Mob *, const char *);
AssetSelection SgList_GetCurrent(void);
void LayoutMob_ShowPart(Mob *, int, unsigned char);
void Mob_Draw(void *, int, float, float);
void DungeonHud_DrawCounters(DungeonHud *);
void SgEntry_Dtor(AssetSelection *, int);
void DungeonLog_Draw(DungeonHud *);
void DungeonHud_DrawMessage(DungeonHud *);
bool Event_IsActive();
void DungeonHud_DrawOverlay(DungeonHud *);
void DungeonHud_DrawMinimap(DungeonHud *);
void DungeonHud_DrawFloorNumber(DungeonHud *);
void DungeonHud_DrawSgIcons(DungeonHud *);

void DungeonHud_Draw(DungeonHud *m)
{
    if (!(g_GameState.flags & GAME_FIELD_ACTIVE))
        return;
    if (!(m->flags & 1))
        return;
    if (m->flags & 0x20)
        return;
    if (!(m->flags & 4)) {
        int idx = LayoutMob_FindPart(((Mob *)m->statusMob), D_089BBD48);
        AssetSelection sel;
        sel = SgList_GetCurrent();
        LayoutMob_ShowPart(((Mob *)m->statusMob), idx, sel.unlocked);
        Mob_Draw(((Mob *)m->statusMob)->layout, 0, 0.0f, 0.0f);
        DungeonHud_DrawCounters(m);
        SgEntry_Dtor(&sel, 2);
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
