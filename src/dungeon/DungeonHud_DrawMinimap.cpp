#include "game/actor_kinds.h"
#include "game/mob.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/vec.h"
#include "game/dungeon_hud.h"
#include "game/save.h"
#include "game/rect.h"
#include "game/actor_funcs.h"
#include "game/dungeon_hud_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/dungeon_hud_globals.h"
extern "C" {
void GfxCmd_PushScissor(float x, float y, struct Rect *r, int a, int b);
void Minimap_Draw(void *map, void *marks, float x, float y, struct Vec3A *c, int field, float scale, int radius,
    int alpha, int pri, int mode);

void DungeonHud_DrawMinimap(DungeonHud *dungeonHud)
{
    if (BgField_GetMap()) {
        void *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
        MobPart *sub = &((MobPart *)((MobLayout *)((Mob *)dungeonHud->statusMob)->layout)->parts)[11];
        struct Vec3A pos;
        struct Rect r;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        if (actor)
            Actor_GetPos((Actor *)actor, &pos);
        float fade = sub->color.rgba[3] * 255.0f / 128.0f;
        r.x = (int)(sub->mtx[12] + 4.0f);
        r.y = (int)(sub->mtx[13] + 4.0f);
        int alpha = (int)fade;
        r.w = (int)(sub->mtx[12] + 65.0f);
        r.h = (int)(sub->mtx[13] + 65.0f);
        GfxCmd_PushScissor(0.0f, 0.0f, &r, 0, 6);
        Minimap_Draw((void *)BgField_GetMap(), &g_DungeonHud->minimapFlags, sub->mtx[12] + 35.0f, sub->mtx[13] + 35.0f,
            &pos, g_GameState.area, 4.0f, 5, alpha, 6, 0);
        r.x = 0;
        r.y = 0;
        r.w = 480;
        r.h = 272;
        GfxCmd_PushScissor(0.0f, 0.0f, &r, 0, 6);
    }
}
}
