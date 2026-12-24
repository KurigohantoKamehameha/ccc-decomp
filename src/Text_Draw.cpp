#include "game/gfx_vertex.h"
#include "game/gfx_cmds.h"
#include "game/gfx_cmd_funcs.h"
#include "game/psp_funcs.h"
#include "game/text_funcs.h"

extern "C" {
int Text_Draw(float x, float y, int w, int h, const char *str, int align, unsigned int color, float sx, float sy, int blend, unsigned int f1C, int a7, int s5, int s4, int s3)
{
    if (str) {
        struct GfxTextCmd *o = (GfxTextCmd *)GfxCmd_New(0x58);
        if (o) {
            int len;
            int i;
            GfxCmd_Push((GfxCmd *)o, a7, s5);
            o->type = 4;
            o->scaleX = sx;
            o->scaleY = sy;
            o->x = (float)(int)x;
            o->y = (float)(int)y;
            o->align = align;
            o->blend = blend;
            o->image = f1C;
            o->wrap = -1;
            o->fadeSpan = 0;
            o->charDelay = 0;
            o->time = -1;
            o->color = color;
            o->charTimes = 0;
            o->font = (Font *)s4;
            o->rubyFont = (Font *)s3;
            if (w == -1)
                o->charWidth = 0x10;
            else
                o->charWidth = w;
            if (h == -1)
                o->charHeight = 0x18;
            else
                o->charHeight = h;
            o->glyphCount = Text_Parse((char *)str, o->charWidth, o->charHeight, -1, -1, 0, 0, 0, 0, &len, 10);
            o->text = Text_Expand((char *)str, 0, len + 1);
            o->vertices = sceGuGetMemory(o->glyphCount * 0x60);
            for (i = 0; i < o->glyphCount * 4; i++) {
                ((struct TexColorVertex *)o->vertices)[i].color = color;
            }
            return 1;
        }
    }
    return 0;
}
}
