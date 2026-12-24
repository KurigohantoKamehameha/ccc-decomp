#include "game/gfx_vertex.h"
#include "game/funcs.h"
struct TextObj {
    int type;
    int next;
    float x;
    float y;
    float scaleX;
    float scaleY;
    int blend;
    unsigned int image;
    int glyphCount;
    int wrap;
    int align;
    unsigned int color;
    int fadeSpan;
    int charDelay;
    int time;
    int charWidth;
    int charHeight;
    int charTimes;
    void *text;
    struct TexColorVertex *vertices;
    int font;
    int rubyFont;
};
struct TextObj *GfxCmd_New(int);
void GfxCmd_Push(struct TextObj *, int, int);
struct TexColorVertex *sceGuGetMemory(int);
int Text_Draw(float x, float y, int w, int h, const char *str, int align, unsigned int color, float sx, float sy, int blend, unsigned int f1C, int a7, int s5, int s4, int s3) {
    if (str) {
        struct TextObj *o = GfxCmd_New(0x58);
        if (o) {
            int len;
            int i;
            GfxCmd_Push(o, a7, s5);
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
            o->font = s4;
            o->rubyFont = s3;
            if (w == -1) o->charWidth = 0x10; else o->charWidth = w;
            if (h == -1) o->charHeight = 0x18; else o->charHeight = h;
            o->glyphCount = Text_Parse(str, o->charWidth, o->charHeight, -1, -1, 0, 0, 0, 0, &len, 10);
            o->text = Text_Expand(str, 0, len + 1);
            o->vertices = sceGuGetMemory(o->glyphCount * 0x60);
            for (i = 0; i < o->glyphCount * 4; i++) {
                o->vertices[i].color = color;
            }
            return 1;
        }
    }
    return 0;
}
