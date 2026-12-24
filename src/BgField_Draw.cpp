#include "game/save.h"
#include "game/bg_field.h"
#include "game/game_flags.h"
#include "game/bg_field_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/camera_globals.h"

extern "C" {

void BgField_Draw(BgField *bgField)
{
    GameCamera_ApplyViewport((GameCamera *)g_Camera, 0);
    if (!(bgField->flags & 1))
        BgField_DrawModels(bgField);
    else if (g_GameState.flags & GAME_DUNGEON)
        BgField_DrawDungeon(bgField);
    else
        BgField_DrawModels(bgField);
}
}
