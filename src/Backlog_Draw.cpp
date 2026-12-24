#include "game/mob_part.h"
#include "game/backlog_buffer.h"
#include "game/rect.h"
#include "game/mob_layout.h"
#include "game/scroll_bar.h"
#include "game/backlog.h"
#include "game/text_buf_funcs.h"
#include "game/field_funcs.h"
#include "game/gfx_cmd_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/mob_funcs.h"
#include "game/backlog_funcs.h"
#include "game/layout_funcs.h"

typedef struct Res {
    int f0;
    MobLayout *lay;
} Res;

extern "C" {
int Text_Parse(const char *, int, int, int, int, int *, int *, int, int, int *, int);
void Text_Expand(const char *, char *, int);
void Text_DrawFormatted(float, float, float, float, int, int, int, int, int, int, const char *, int, unsigned int, int,
    int, int, int, int, int);
}

void Backlog_Draw(Backlog *o)
{
    int lines = 0;
    int length;
    if (Field_HasFlag(0x80)) {
        int layer = 4;
        int pri = 1;
        if (((BacklogBuffer *)o->log)) {
            Rect rect;
            MobPart *item;
            const char **text;
            const char **name;
            float x, y;
            int state, row, n, i;
            unsigned int color;
            ((Res *)o->mob)->lay->layer = layer;
            {
                int zero = 0;
                ((MobPart *)((Res *)o->mob)->lay->parts)->priority = zero;
            }
            Mob_Draw((Script *)(((Res *)o->mob)->lay), 0, 0.0f, 0.0f);
            item = ((MobPart *)((Res *)o->mob)->lay->parts) + 3;
            text = ((BacklogBuffer *)o->log)->lines;
            name = text + ((BacklogBuffer *)o->log)->capacity;
            rect.x = 0;
            rect.y = (int)(item->mtx[13] - 8.0f);
            rect.w = 480;
            rect.h = 243;
            GfxCmd_PushScissor(&rect, layer, pri, 0.0f, 0.0f);
            y = item->mtx[13] + o->scrollOffset;
            x = item->mtx[12] - 30.0f;
            y += o->scroll;
            state = o->state;
            row = ((BacklogBuffer *)o->log)->head;
            switch (state) {
            case 1:
                row -= 2;
                n = ((BacklogBuffer *)o->log)->count - 1;
                break;
            case 2:
                row -= 3;
                n = ((BacklogBuffer *)o->log)->count - 2;
                break;
            default:
                row -= 1;
                n = ((BacklogBuffer *)o->log)->count;
                break;
            }
            color = item->color.rgba[3] << 24 | 0xC4EF01;
            for (i = 0; i < n; i++, row--) {
                int k = row & (((BacklogBuffer *)o->log)->capacity - 1);
                if (text[k]) {
                    length = Text_Parse(text[k], -1, -1, -1, -1, 0, &lines, 0, 0, &length, 10);
                    if (y > -272.0f && y < 515.0f) {
                        int left = 144;
                        if (!name[k])
                            left = (int)x;
                        Text_Expand(text[k], TextBuf_Reserve(length + 1), length + 1);
                        Text_DrawFormatted((float)(left + 8), y - (float)(lines * 24) + 8.0f, 1.0f, 1.0f, 15, -1, 0, 0,
                            -1, ((BacklogBuffer *)o->log)->font, text[k], 160, color, 0, 0x200000, layer, pri, 0, 0);
                        if (name[k])
                            Text_DrawFormatted(x + 8.0f, y - (float)(lines * 24) + 8.0f, 1.0f, 1.0f, 15, -1, 0, 0, -1,
                                ((BacklogBuffer *)o->log)->font, name[k], 160, color, 0, 0x200000, layer, pri, 0, 0);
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
