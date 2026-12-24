#include "game/gfx_vertex.h"
#include "game/gfx_cmds.h"
#include "game/gfx_cmd_funcs.h"
#include "game/psp_funcs.h"
#include "game/text_funcs.h"

extern "C" {
int Text_DrawTwoColor(float x, float y, int w, int h, const char *str, int align, unsigned int col1, unsigned int col2, float sx, float sy, int blend, unsigned int f1C, int s7, int s6, int s5, int s4)
{
    struct GfxTextCmd *o = (GfxTextCmd *)GfxCmd_New(0x58);
    if (o) {
        int len;
        int i;
        GfxCmd_Push((GfxCmd *)o, s7, s6);
        o->type = 4;
        {
            o->x = (float)(int)x;
            o->y = (float)(int)y;
            o->scaleX = sx;
            o->scaleY = sy;
            o->blend = blend;
            o->image = f1C;
        }
        o->align = align;
        o->wrap = -1;
        o->fadeSpan = 0;
        o->charDelay = 0;
        o->time = -1;
        o->color = col1;
        o->charTimes = 0;
        o->font = (Font *)s5;
        o->rubyFont = (Font *)s4;
        if (w == -1)
            o->charWidth = 0x10;
        else
            o->charWidth = w;
        if (h == -1)
            o->charHeight = 0x18;
        else
            o->charHeight = h;
        o->glyphCount = Text_Parse((char *)str, 0x10, 0x18, -1, -1, 0, 0, 0, 0, &len, 10);
        o->text = Text_Expand((char *)str, 0, len + 1);
        o->vertices = sceGuGetMemory(o->glyphCount * 0x60);
        for (i = 0; i < o->glyphCount * 4; i += 4) {
            o->vertices[i].color = col1;
            o->vertices[i + 1].color = col1;
            o->vertices[i + 2].color = col2;
            o->vertices[i + 3].color = col2;
        }
        return 1;
    }
    return 0;
}
}
