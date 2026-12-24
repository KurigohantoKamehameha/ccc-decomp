#include "game/save.h"
#include "game/bg_field.h"
#include "game/game_flags.h"

extern "C" {
extern void *g_Camera;
void GameCamera_ApplyViewport(void *, int);
void BgField_DrawModels(struct BgField *);
void BgField_DrawDungeon(struct BgField *);

void BgField_Draw(BgField *bgField)
{
    GameCamera_ApplyViewport(g_Camera, 0);
    if (!(bgField->flags & 1))
        BgField_DrawModels(bgField);
    else if (g_GameState.flags & GAME_DUNGEON)
        BgField_DrawDungeon(bgField);
    else
        BgField_DrawModels(bgField);
}
}
