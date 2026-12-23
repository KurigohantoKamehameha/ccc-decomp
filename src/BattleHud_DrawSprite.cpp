#include "game/battle_digits.h"

extern "C" {
struct SpriteInfo {
    char pad00[12];
    int x, y;
};

SpriteInfo *TexBank_GetImage(int);
int Gfx_DrawSprite(unsigned, int, int, float, float, float, float, float, int, int, int);

int BattleHud_DrawSprite(float x, float y, float sx, float sy, float angle,
                  unsigned color, int a, int b, int id, int layer, int priority,
                  unsigned char right, unsigned char down)
{
    SpriteInfo *sprite = TexBank_GetImage(id);
    if (!sprite) return 0;
    int dx, dy;
    dx = right ? sprite->x : (int)(0u - sprite->x);
    dy = down ? sprite->y : (int)(0u - sprite->y);
    return Gfx_DrawSprite(color, a, b, (int)(x + dx), (int)(y + dy), sx, sy, angle, id, layer, priority);
}
}
