#include "game/battle_hud_funcs.h"
#include "game/gfx_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
struct BattleVertex {
    float u, v;
    unsigned color;
    float x, y, z;
};

int BattleHud_DrawImageRect(unsigned int color, int texture, int, int mode, int priority, float x, float y, float width, float height, float u, float v)
{
    BattleVertex quad[4];
    memset(quad, 0, sizeof(quad));
    quad[0].x = x;
    quad[0].y = y;
    quad[0].z = 0.0f;
    quad[0].u = u;
    quad[0].v = v;
    quad[1].x = x + width;
    quad[1].y = y;
    quad[1].z = 0.0f;
    quad[1].u = u + width;
    quad[1].v = v;
    quad[2].x = x;
    quad[2].y = y + height;
    quad[2].z = 0.0f;
    quad[2].u = u;
    quad[2].v = v + height;
    quad[3].x = x + width;
    quad[3].y = y + height;
    quad[3].z = 0.0f;
    quad[3].u = u + width;
    quad[3].v = v + height;
    for (int i = 0; i < 4; ++i)
        quad[i].color = color;
    return Gfx_DrawPoly((TexColorVertex *)quad, 0, mode, texture, 0, priority, 0.0f, 0.0f);
}
}
