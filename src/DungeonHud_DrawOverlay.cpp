#include "game/gfx_vertex.h"
#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/dungeon_hud_funcs.h"
#include "game/gfx_funcs.h"
#include "game/libc_funcs.h"
#include "game/minimap_funcs.h"
extern "C" {
void DungeonHud_DrawOverlay(DungeonHud *dungeonHud)
{
    char *a = (char *)Actor_FindByKind(0);
    if (a) {
        TexColorVertex v[4];
        memset(v, 0, sizeof(v));
        v[0].x = 0.0f;
        v[0].y = 0.0f;
        v[0].z = 0.0f;
        v[1].x = 480.0f;
        v[1].y = 0.0f;
        v[1].z = 0.0f;
        v[2].x = 0.0f;
        v[2].y = 272.0f;
        v[2].z = 0.0f;
        v[3].x = 480.0f;
        v[3].y = 272.0f;
        v[3].z = 0.0f;
        for (int i = 0; i < 4; i++)
            v[i].color = 0x64000000;
        Gfx_DrawPoly(v, 0, 0, -1, 0, 12, 0.0f, 0.0f);
        Minimap_Draw((Minimap *)BgField_GetMap(), (Marks *)(((char *)dungeonHud) + 0x150), (Vec3 *)(a + 0xA20), g_GameState.area, 999, 0xFF, 12, 0, 240.0f, 116.0f, 4.0f);
    }
}
}
