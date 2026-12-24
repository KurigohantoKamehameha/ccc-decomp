#include "game/save.h"
#include "game/bg_field.h"
#include "game/game_flags.h"

extern "C" {
extern void *g_Camera;
void GameCamera_ApplyViewport(void *, int);
void BgField_DrawModels(struct BgField *);
void BgField_DrawDungeon(struct BgField *);

void BgField_Draw(struct BgField *o)
{
    GameCamera_ApplyViewport(g_Camera, 0);
    if (!(o->flags & 1))
        BgField_DrawModels(o);
    else if (g_GameState.flags & GAME_DUNGEON)
        BgField_DrawDungeon(o);
    else
        BgField_DrawModels(o);
}
}
