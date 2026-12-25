#include "game/libc_funcs.h"
#include "game/battle_hud_funcs.h"

extern "C" {
struct BattleVertex {
    float u, v;
    unsigned color;
    float x, y, z;
};

int Gfx_DrawPoly(BattleVertex *, float, float, int, int, int, int, int);

void BattleHud_FillRect(
    unsigned int color, int texture, int mode, int priority, float x, float y, float width, float height)
{
    BattleVertex quad[4];
    memset(quad, 0, sizeof(quad));
    quad[0].z = 0.0f;
    quad[1].z = 0.0f;
    quad[2].z = 0.0f;
    quad[3].z = 0.0f;
    for (int i = 0; i < 4; i++)
        quad[i].color = color;
    if (texture == -1) {
        quad[0].x = x;
        quad[0].y = y;
        quad[1].x = x + width;
        quad[1].y = y;
        quad[2].x = x;
        quad[2].y = y + height;
        quad[3].x = x + width;
        quad[3].y = y + height;
        Gfx_DrawPoly(quad, 0.0f, 0.0f, mode, 0, texture, 0, priority);
    } else if (texture == 0x10003) {
        float step = 17.066668f;
        for (int i = 0; i < 15; i++) {
            float x = (float)(i * 32);
            quad[0].x = x;
            quad[0].y = 0.0f;
            quad[1].x = quad[0].x + 32.0f;
            quad[1].y = 0.0f;
            quad[2].x = x;
            quad[2].y = 272.0f;
            quad[3].x = quad[2].x + 32.0f;
            quad[3].y = 272.0f;
            float u = (float)i * step;
            quad[0].u = u;
            quad[0].v = 0.0f;
            quad[1].u = quad[0].u + step;
            quad[1].v = 0.0f;
            quad[2].u = u;
            quad[2].v = 128.0f;
            quad[3].u = quad[2].u + step;
            quad[3].v = 128.0f;
            Gfx_DrawPoly(quad, 0.0f, 0.0f, mode, 0, texture, 0, priority);
        }
    }
}
}
