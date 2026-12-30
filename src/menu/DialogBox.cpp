#include "game/dialog_box_funcs.h"
#include "game/dialog_globals.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_layout.h"
#include "game/skill_icon_funcs.h"
#include "game/text_buf_funcs.h"
#include "game/text_funcs.h"
#include "game/text_scroll.h"

void DialogBox_SetTextLayer(int x)
{
    g_DialogTextLayer = x;
}

int DialogBox_GetTextLayer(void)
{
    int ret;
    if (g_DialogTextLayer >= 0) {
        ret = g_DialogTextLayer;
    } else {
        ret = 0x0;
    }
    return ret;
}

typedef struct Item {
    char pad0[0x1C];
    char *text;
    char pad20[4];
    TextScroll *scroll;
    char pad28[0x38 - 0x28];
    float x;
    char pad3C[0x58 - 0x3C];
    float y;
} Item;

int DialogBox_DrawFullScreenArrow(void *script, Item *renderTask, float *x, float *y)
{
    TextScroll *sc = renderTask->scroll;
    int m;
    int w;
    int h;
    int n;
    char *buf;
    char *text;
    n = Text_Parse(renderTask->text, sc->width, sc->height, -1, -1, 0, 0, 0, 0, &n, 10);
    text = renderTask->text;
    buf = TextBuf_Reserve(n + 1);
    buf = Text_Expand(text, buf, n + 1);
    Text_Parse(buf, sc->width, sc->height, -1, -1, &w, &h, sc->charDelay, &m, 0, sc->width);
    if (sc->align & 2) {
        w >>= 1;
        *x = renderTask->x + w;
    } else {
        *x = renderTask->x + w;
    }
    if (sc->align & 4) {
        *y = renderTask->y;
        *y -= (h * 14) >> 1;
        *y += h * sc->height;
    } else {
        *y = renderTask->y + h * sc->height;
    }
    return 1;
}

void DialogBox_SetOutline(int x)
{
    g_DialogOutline = x;
}

void DialogBox_SetFrameLayer(int layer)
{
    MobLayout *layout;
    g_DialogWindowLayer = layer;
    if (layer <= 0) {
        layout = (MobLayout *)LayoutRes_Get(0x34, 0);
        if (layout)
            layout->layer = 0;
        layout = (MobLayout *)LayoutRes_Get(0x35, 0);
        if (layout)
            layout->layer = 0;
    } else {
        layout = (MobLayout *)LayoutRes_Get(0x34, 1);
        if (layout)
            layout->layer = layer;
        layout = (MobLayout *)LayoutRes_Get(0x35, 1);
        if (layout)
            layout->layer = layer;
    }
}

int DialogBox_GetFrameLayer(void)
{
    int ret;
    if (g_DialogWindowLayer >= 0) {
        ret = g_DialogWindowLayer;
    } else {
        ret = 0x0;
    }
    return ret;
}

struct Sub1 {
    int flags;
    int frame;
    char pad08[0x8];
    int priority;
    char pad14[0x8];
    int data;
    char pad20[0x4];
    struct TextScroll *scroll;
    char pad28[0x10];
    float baseX;
    char pad3C[0x1C];
    float baseY;
    char pad5C[0x3C];
    float baseScaleX;
    char pad9C[0x18];
    float baseScaleY;
    char padB8[0xCC];

    union {
        unsigned int color;

        struct {
            unsigned char r, g, b, a;
        } c;
    } u;
};

int DialogBox_DrawText(MobLayout *mobLayout, Sub1 *a1)
{
    struct TextScroll *info = a1->scroll;
    void *p;
    if (!info) {
        return 1;
    }
    if ((g_DialogTextLayer & g_DialogWindowLayer) < 0) {
        if (g_DialogOutline) {
            int y, x;
            for (y = -1; y < 2; y++) {
                for (x = -1; x < 2; x++) {
                    if (x || y) {
                        Text_DrawFormatted(a1->baseX + (float)(x * 2), a1->baseY + (float)(y * 2), a1->baseScaleX,
                            a1->baseScaleY, info->width, info->height, info->fadeSpan << 8, info->charDelay << 8,
                            info->position, info->wrap, (const char *)a1->data, info->align | 0x40,
                            (unsigned int)a1->u.c.a << 24, 0, a1->frame, mobLayout->layer, a1->priority, 0, 0);
                    }
                }
            }
        }
        Text_DrawFormatted(a1->baseX, a1->baseY, a1->baseScaleX, a1->baseScaleY, info->width, info->height,
            info->fadeSpan << 8, info->charDelay << 8, info->position, info->wrap, (const char *)a1->data,
            info->align | 0x80, a1->u.color, 0, a1->frame, mobLayout->layer, a1->priority, 0, 0);
    } else {
        int lim;
        if (g_DialogTextLayer < g_DialogWindowLayer) {
            lim = g_DialogWindowLayer;
        } else {
            lim = g_DialogTextLayer;
        }
        Text_DrawFormatted(a1->baseX, a1->baseY, a1->baseScaleX, a1->baseScaleY, info->width, info->height,
            info->fadeSpan << 8, info->charDelay << 8, info->position, info->wrap, (const char *)a1->data,
            info->align | 0x80, a1->u.color, 0, a1->frame, lim + 1, a1->priority, 0, 0);
    }
    p = (void *)SkillIcon_Get();
    if (p) {
        SkillIcon_RequestFromDialog((SkillIcon *)p);
    }
    return 1;
}
