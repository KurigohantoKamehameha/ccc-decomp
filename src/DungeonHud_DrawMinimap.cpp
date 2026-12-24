#include "game/vec.h"
#include "game/dungeon_hud.h"
#include "game/save.h"
extern "C" {
struct Rect {
    int x0, y0, x1, y1;
};
struct Sub14A0 {
    char pad0[0x187];
    unsigned char alpha;
    char pad1[0x48];
    float x;
    float y;
};
struct Sub88 {
    char pad[0x14A0];
    struct Sub14A0 mapPart;
};
struct Sub4 {
    char pad[0x88];
    struct Sub88 *parts;
};
struct Sub48 {
    int flags;
    struct Sub4 *layout;
};


extern struct DungeonHud *g_DungeonHud;
void *BgField_GetMap(void);
void *Actor_FindByKind(int);
void Actor_GetPos(void *, struct Vec3A *);
void GfxCmd_PushScissor(float x, float y, struct Rect *r, int a, int b);
void Minimap_Draw(void *map, void *marks, float x, float y, struct Vec3A *c, int field, float scale, int radius, int alpha, int pri, int mode);
void DungeonHud_DrawMinimap(struct DungeonHud *o) {
    if (BgField_GetMap()) {
        void *actor = Actor_FindByKind(0);
        struct Sub14A0 *sub = &((struct Sub48 *)o->statusMob)->layout->parts->mapPart;
        struct Vec3A pos;
        struct Rect r;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        if (actor) Actor_GetPos(actor, &pos);
        float fade = sub->alpha * 255.0f / 128.0f;
        r.x0 = (int)(sub->x + 4.0f);
        r.y0 = (int)(sub->y + 4.0f);
        int alpha = (int)fade;
        r.x1 = (int)(sub->x + 65.0f);
        r.y1 = (int)(sub->y + 65.0f);
        GfxCmd_PushScissor(0.0f, 0.0f, &r, 0, 6);
        Minimap_Draw(BgField_GetMap(), ((char *)&g_DungeonHud->minimapFlags), sub->x + 35.0f, sub->y + 35.0f, &pos, g_GameState.area, 4.0f, 5, alpha, 6, 0);
        r.x0 = 0;
        r.y0 = 0;
        r.x1 = 480;
        r.y1 = 272;
        GfxCmd_PushScissor(0.0f, 0.0f, &r, 0, 6);
    }
}
}
