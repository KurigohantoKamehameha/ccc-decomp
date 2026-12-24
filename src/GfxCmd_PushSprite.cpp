#include "game/funcs.h"
#include "game/protos.h"
struct GfxSpriteCmd { int type; GfxSpriteCmd *next; float x, y, scaleX, scaleY, rotation; int flip; int texture; int blend; int color; };
extern "C" int GfxCmd_PushSprite(int a, int b, int c, int d, int layer, int pri, float x0, float y0, float x1, float y1, float x2)
{
    GfxSpriteCmd *cmd = (GfxSpriteCmd *)GfxCmd_New(0x2C);
    if (!cmd)
        return 0;
    GfxCmd_Push(cmd, layer, pri);
    cmd->type = 1;
    cmd->x = x0;
    cmd->y = y0;
    cmd->scaleX = x1;
    cmd->scaleY = y1;
    cmd->rotation = x2;
    cmd->blend = b;
    cmd->flip = c;
    cmd->texture = d;
    cmd->color = a;
    return 1;
}
