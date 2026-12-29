#include "game/tex_ref.h"
#include "game/gfx_funcs.h"
#include "game/battle_digits.h"
#include "game/battle_hud_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {

int BattleHud_DrawSprite(float x, float y, float sx, float sy, float angle, unsigned color, int a, int b, int id,
    int layer, int priority, unsigned char right, unsigned char down)
{
    TexRef *sprite = (TexRef *)TexBank_GetImage(id);
    if (!sprite)
        return 0;
    int dx, dy;
    dx = right ? sprite->halfWidth : (int)(0u - sprite->halfWidth);
    dy = down ? sprite->halfHeight : (int)(0u - sprite->halfHeight);
    return Gfx_DrawSprite((int)(x + dx), (int)(y + dy), sx, sy, angle, color, a, b, id, layer, priority);
}
}
