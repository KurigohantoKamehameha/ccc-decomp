#include "game/rect.h"
#include "game/mob_layout.h"
#include "game/scroll_bar.h"
#include "game/backlog.h"
typedef struct Item { char p0[0x10]; int pri; char p14[0x173]; unsigned char alpha; char p188[0x48]; float x, y; char p1D8[8]; } Item;

typedef struct Res { int f0; MobLayout *lay; } Res;
typedef struct Log { int head; int cap; int count; int fC; int font; char *text[1]; } Log;


extern "C" {
int Field_HasFlag(int);
void Mob_Draw(MobLayout *, int, float, float);
int GfxCmd_PushScissor(Rect *, int, int, float, float);
int Text_Parse(char *, int, int, int, int, int *, int *, int, int, int *, int);
char *TextBuf_Reserve(int);
void Text_Expand(char *, char *, int);
void Text_DrawFormatted(float, float, float, float, int, int, int, int, int, int, char *, int, unsigned int, int, int, int, int, int, int);
void ScrollBar_SetLayer(ScrollBar *, int);
void ScrollBar_SetPriority(ScrollBar *, int);
void ScrollBar_Draw(ScrollBar *);
}
extern "C"
void Backlog_Draw(Backlog *o)
{
    int lines = 0;
    int length;
    if (Field_HasFlag(0x80)) {
        int layer = 4;
        int pri = 1;
        if (((Log *)o->log)) {
            Rect rect;
            Item *item;
            char **text;
            char **name;
            float x, y;
            int state, row, n, i;
            unsigned int color;
            ((Res *)o->mob)->lay->layer = layer;
            { int zero = 0; ((Item *)((Res *)o->mob)->lay->parts)->pri = zero; }
            Mob_Draw(((Res *)o->mob)->lay, 0, 0.0f, 0.0f);
            item = ((Item *)((Res *)o->mob)->lay->parts) + 3;
            text = ((Log *)o->log)->text;
            name = text + ((Log *)o->log)->cap;
            rect.x = 0;
            rect.y = (int)(item->y - 8.0f);
            rect.w = 480;
            rect.h = 243;
            GfxCmd_PushScissor(&rect, layer, pri, 0.0f, 0.0f);
            y = item->y + o->scrollOffset;
            x = item->x - 30.0f;
            y += o->scroll;
            state = o->state;
            row = ((Log *)o->log)->head;
            switch (state) {
            case 1:
                row -= 2;
                n = ((Log *)o->log)->count - 1;
                break;
            case 2:
                row -= 3;
                n = ((Log *)o->log)->count - 2;
                break;
            default:
                row -= 1;
                n = ((Log *)o->log)->count;
                break;
            }
            color = item->alpha << 24 | 0xC4EF01;
            for (i = 0; i < n; i++, row--) {
                int k = row & (((Log *)o->log)->cap - 1);
                if (text[k]) {
                    length = Text_Parse(text[k], -1, -1, -1, -1, 0, &lines, 0, 0, &length, 10);
                    if (y > -272.0f && y < 515.0f) {
                        int left = 144;
                        if (!name[k]) left = (int)x;
                        Text_Expand(text[k], TextBuf_Reserve(length + 1), length + 1);
                        Text_DrawFormatted((float)(left + 8), y - (float)(lines * 24) + 8.0f, 1.0f, 1.0f, 15, -1, 0, 0, -1, ((Log *)o->log)->font, text[k], 160, color, 0, 0x200000, layer, pri, 0, 0);
                        if (name[k]) Text_DrawFormatted(x + 8.0f, y - (float)(lines * 24) + 8.0f, 1.0f, 1.0f, 15, -1, 0, 0, -1, ((Log *)o->log)->font, name[k], 160, color, 0, 0x200000, layer, pri, 0, 0);
                    }
                    y -= (float)(lines * 24);
                } else {
                    y -= 24.0f;
                }
            }
            rect.x = 0;
            rect.y = 0;
            rect.w = 480;
            rect.h = 272;
            GfxCmd_PushScissor(&rect, layer, pri, 0.0f, 0.0f);
            ScrollBar_SetLayer(((ScrollBar *)&o->bar), layer);
            ScrollBar_SetPriority(((ScrollBar *)&o->bar), pri);
        }
        ScrollBar_Draw(((ScrollBar *)&o->bar));
    }
}
