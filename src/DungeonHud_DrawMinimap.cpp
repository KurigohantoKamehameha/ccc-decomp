#include "game/vec.h"

extern "C" {
struct Rect {
    int x0, y0, x1, y1;
};
struct Sub14A0 {
    char pad0[0x187];
    unsigned char f187;
    char pad1[0x1D0 - 0x188];
    float f1D0;
    float f1D4;
};
struct Sub88 {
    char pad[0x14A0];
    struct Sub14A0 f14A0;
};
struct Sub4 {
    char pad[0x88];
    struct Sub88 *f88;
};
struct Sub48 {
    int f0;
    struct Sub4 *f4;
};
struct Obj {
    char pad[0x48];
    struct Sub48 *f48;
};
struct GameState {
    char pad[0x1C];
    int f1C;
};
struct Hud {
    char pad[0x150];
    char f150[4];
};
extern struct GameState g_GameState;
extern struct Hud *g_DungeonHud;
void *BgField_GetMap(void);
void *Actor_FindByKind(int);
void Actor_GetPos(void *, struct Vec3A *);
void GfxCmd_PushScissor(float x, float y, struct Rect *r, int a, int b);
void Minimap_Draw(void *map, void *marks, float x, float y, struct Vec3A *c, int field, float scale, int radius, int alpha, int pri, int mode);
void DungeonHud_DrawMinimap(struct Obj *o) {
    if (BgField_GetMap()) {
        void *actor = Actor_FindByKind(0);
        struct Sub14A0 *sub = &o->f48->f4->f88->f14A0;
        struct Vec3A pos;
        struct Rect r;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        if (actor) Actor_GetPos(actor, &pos);
        float fade = sub->f187 * 255.0f / 128.0f;
        r.x0 = (int)(sub->f1D0 + 4.0f);
        r.y0 = (int)(sub->f1D4 + 4.0f);
        int alpha = (int)fade;
        r.x1 = (int)(sub->f1D0 + 65.0f);
        r.y1 = (int)(sub->f1D4 + 65.0f);
        GfxCmd_PushScissor(0.0f, 0.0f, &r, 0, 6);
        Minimap_Draw(BgField_GetMap(), g_DungeonHud->f150, sub->f1D0 + 35.0f, sub->f1D4 + 35.0f, &pos, g_GameState.f1C, 4.0f, 5, alpha, 6, 0);
        r.x0 = 0;
        r.y0 = 0;
        r.x1 = 480;
        r.y1 = 272;
        GfxCmd_PushScissor(0.0f, 0.0f, &r, 0, 6);
    }
}
}
