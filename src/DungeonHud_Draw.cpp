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

void DungeonHud_Draw(DungeonHud *dungeonHud)
{
    if (!(g_GameState.flags & GAME_FIELD_ACTIVE))
        return;
    if (!(dungeonHud->flags & 1))
        return;
    if (dungeonHud->flags & 0x20)
        return;
    if (!(dungeonHud->flags & 4)) {
        int idx = LayoutMob_FindPart(((Mob *)dungeonHud->statusMob), D_089BBD48);
        AssetSelection sel;
        sel = SgList_GetCurrent();
        LayoutMob_ShowPart(((Mob *)dungeonHud->statusMob), idx, sel.unlocked);
        Mob_Draw(((Mob *)dungeonHud->statusMob)->layout, 0, 0.0f, 0.0f);
        DungeonHud_DrawCounters(dungeonHud);
        SgEntry_Dtor(&sel, 2);
    }
    if (!(dungeonHud->flags & 0x10)) {
        DungeonLog_Draw(dungeonHud);
        DungeonHud_DrawMessage(dungeonHud);
    }
    if (dungeonHud->flags & 4)
        return;
    if (dungeonHud->flags & 8) {
        if (!Event_IsActive() && !(dungeonHud->flags & 2))
            DungeonHud_DrawOverlay(dungeonHud);
    } else if (!(dungeonHud->flags & 2)) {
        DungeonHud_DrawMinimap(dungeonHud);
    }
    DungeonHud_DrawFloorNumber(dungeonHud);
    DungeonHud_DrawSgIcons(dungeonHud);
}
}
