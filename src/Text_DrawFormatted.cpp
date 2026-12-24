#include "game/gfx_vertex.h"
#include "game/gfx_cmds.h"

extern "C" {
int *GfxCmd_New(int);
int GfxCmd_Push(struct GfxTextCmd *, int, int);
struct TexColorVertex *sceGuGetMemory(int);
int Text_Parse(const char *, int, int, int, int, int *, int *, int, int *, int *, int);
char *Text_Expand(const char *, char *, int);
int atoi(const char *);

int Text_DrawFormatted(float x, float y, int w, int h, int speed, int adv, int time, int f24, const char *str,
    int align, int color, float sx, float sy, int blend, unsigned int f1C, int a7, int s5, int s4, int s3)
{
    int skip = 0;
    if (str) {
        struct GfxTextCmd *o = (struct GfxTextCmd *)GfxCmd_New(0x58);
        if (o) {
            int len;
            char buf[4];
            const char *p;
            GfxCmd_Push(o, a7, s5);
            o->type = 4;
            o->x = (float)(int)x;
            o->y = (float)(int)y;
            o->scaleX = sx;
            o->scaleY = sy;
            o->align = align;
            o->blend = blend;
            o->image = f1C;
            o->wrap = f24;
            o->fadeSpan = speed;
            o->charDelay = adv;
            o->time = time;
            o->color = color;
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
            o->glyphCount = Text_Parse(str, o->charWidth, o->charHeight, f24, -1, 0, 0, 0, 0, &len, 10);
            o->text = Text_Expand(str, 0, len + 1);
            o->vertices = sceGuGetMemory(o->glyphCount * 0x60);
            o->charTimes = (int *)GfxCmd_New(o->glyphCount * 4);
            p = o->text;
            {
                int col = color;
                int n = o->glyphCount;
                int i = 0;
                float ratio = (float)(unsigned int)((color >> 24) & 0xFF) / 255.0f;
                int cur = (color >> 24) & 0xFF;
                int count = 0;
                int span = speed;
                int wait = adv;
                int at = 0;
                for (i = 0; i < o->glyphCount * 4;) {
                    char c;
                    if (time != -1) {
                        cur = (time - at) * 255 / span;
                        o->charTimes[count] = at;
                        if (time >= at + span)
                            cur = 255;
                        else if (cur < 0)
                            break;
                    }
                    c = *p;
                    if (((unsigned char)c >= 0x81 && (unsigned char)c < 0xA0) ||
                        ((unsigned char)c >= 0xE0 && (unsigned char)c < 0xFD)) {
                        if (skip) {
                            p += 2;
                            continue;
                        }
                        p += 2;
                    } else {
                        switch (c) {
                        case '#':
                            if (p[1] == 'C') {
                                if (p[2] == 'D' && p[3] == 'E' && p[4] == 'F') {
                                    col = color;
                                    p += 5;
                                    continue;
                                }
                                if (!(o->align & 0x20)) {
                                    int r, g, b;
                                    buf[0] = p[2];
                                    buf[1] = p[3];
                                    buf[2] = p[4];
                                    buf[3] = 0;
                                    r = atoi(buf) & 0xFF;
                                    buf[0] = p[5];
                                    buf[1] = p[6];
                                    buf[2] = p[7];
                                    buf[3] = 0;
                                    g = atoi(buf) & 0xFF;
                                    buf[0] = p[8];
                                    buf[1] = p[9];
                                    buf[2] = p[10];
                                    buf[3] = 0;
                                    b = atoi(buf) & 0xFF;
                                    if (color != (int)(((color >> 24) & 0xFF) << 24))
                                        col = 0xFF000000 | b << 16 | g << 8 | r;
                                }
                                p += 11;
                                continue;
                            }
                            if (p[1] == 'R') {
                                if (p[2] == 'E' && p[3] == 'N' && p[4] == 'D') {
                                    p += 5;
                                    continue;
                                }
                                if (p[2] == 'U' && p[3] == 'B') {
                                    if (p[4] == 'E') {
                                        skip = 0;
                                        p += 5;
                                        continue;
                                    }
                                    if (p[4] == 'S') {
                                        p += 5;
                                        skip = 1;
                                        continue;
                                    }
                                }
                                if (p[2] == 'O' && p[3] == 'F' && p[4] == 'S') {
                                    p += 9;
                                    continue;
                                }
                                p += 11;
                                continue;
                            }
                            if (p[1] == 'S' && p[2] == 'P') {
                                p += 5;
                                if (skip)
                                    continue;
                                break;
                            }
                            if (p[1] == 'S') {
                                switch (p[2]) {
                                case '1':
                                case '2':
                                case '3':
                                case '4':
                                case '5':
                                case '6':
                                case '7':
                                    p += 3;
                                    continue;
                                }
                            } else if (p[1] == 'T') {
                                switch (p[2]) {
                                case '1':
                                    wait = (int)(adv * 5.0f);
                                    p += 3;
                                    continue;
                                case '2':
                                    wait = (int)(adv * 1.5f);
                                    p += 3;
                                    continue;
                                case '3':
                                    wait = (int)(adv * 1.25f);
                                    p += 3;
                                    continue;
                                case '4':
                                    wait = adv;
                                    p += 3;
                                    continue;
                                case '5':
                                    wait = (int)(adv * 0.75f);
                                    p += 3;
                                    continue;
                                case '6':
                                    wait = (int)(adv * 0.5f);
                                    p += 3;
                                    continue;
                                case '7':
                                    wait = (int)(adv * 0.25f);
                                    p += 3;
                                    continue;
                                }
                            }
                            p++;
                            if (skip)
                                continue;
                            break;
                        case '\n':
                        case '\r':
                        case ' ':
                            if (p[1] == 0xD)
                                p++;
                            p++;
                            continue;
                        default:
                            p++;
                            if (skip)
                                continue;
                            break;
                        }
                    }
                    {
                        unsigned int k = ((int)(cur * ratio) & 0xFF) << 24 | (col >> 16 & 0xFF) << 16 |
                                         (col >> 8 & 0xFF) << 8 | (col & 0xFF);
                        o->vertices[i].color = k;
                        o->vertices[i + 1].color = k;
                        o->vertices[i + 2].color = k;
                        o->vertices[i + 3].color = k;
                    }
                    at += wait;
                    i += 4;
                    count++;
                }
                o->glyphCount = count;
            }
            return 1;
        }
    }
    return 0;
}
}
