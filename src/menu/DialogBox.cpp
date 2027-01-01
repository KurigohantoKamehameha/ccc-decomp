#include "game/byte_order.h"
#include "game/ref.h"
#include "game/by_language.h"
#include "game/dialog_box_funcs.h"
#include "game/dialog_globals.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_layout.h"
#include "game/skill_icon_funcs.h"
#include "game/text_buf_funcs.h"
#include "game/text_funcs.h"
#include "game/text_scroll.h"
#ifdef CCC_PORT
#include "text_lines.h"
#define TASK_TEXT TextLines_Get((const RenderTask *)task)
#define CURSOR_TEXT TextLines_Get((const RenderTask *)renderTask)
#define TASK_WRAP TextLines_GetWrap(BY_LANGUAGE(scroll->wrap, 80))
#else
#define TASK_TEXT ((const char *)task->data)
#define CURSOR_TEXT renderTask->text
#define TASK_WRAP scroll->wrap
#endif

void DialogBox_SetTextLayer(int layer)
{
    g_DialogTextLayer = layer;
}

int DialogBox_GetTextLayer(void)
{
    int layer;
    if (g_DialogTextLayer >= 0) {
        layer = g_DialogTextLayer;
    } else {
        layer = 0x0;
    }
    return layer;
}

typedef struct Item {
    char pad0[0x1C];
    REF(char) text;
    char pad20[4];
    REF(TextScroll) scroll;
    char pad28[0x38 - 0x28];
    float x;
    char pad3C[0x58 - 0x3C];
    float y;
} Item;

int DialogBox_FindTextEnd(void *script, Item *renderTask, float *x, float *y)
{
    TextScroll *scroll = renderTask->scroll;
    int lineCount;
    int endX;
    int endLine;
    int length;
    char *expanded;
    char *text;
    length = Text_Parse(CURSOR_TEXT, scroll->width, scroll->height, -1, -1, 0, 0, 0, 0, &length, 10);
    text = (char *)CURSOR_TEXT;
    expanded = TextBuf_Reserve(length + 1);
    expanded = Text_Expand(text, expanded, length + 1);
    Text_Parse(expanded, scroll->width, scroll->height, -1, -1, &endX, &endLine, scroll->charDelay, &lineCount, 0,
        BY_LANGUAGE(scroll->width, ENGLISH_LETTER));
    if (scroll->align & 2) {
        endX >>= 1;
        *x = renderTask->x + endX;
    } else {
        *x = renderTask->x + endX;
    }
    if (scroll->align & 4) {
        *y = renderTask->y;
        *y -= (endLine * 14) >> 1;
        *y += endLine * scroll->height;
    } else {
        *y = renderTask->y + endLine * scroll->height;
    }
    return 1;
}

void DialogBox_SetOutline(int isOutlined)
{
    g_DialogOutline = isOutlined;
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
    REF(struct TextScroll) scroll;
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
            RGBA_BYTES;
        } c;
    } u;
};

int DialogBox_DrawText(MobLayout *mobLayout, Sub1 *task)
{
    struct TextScroll *scroll = task->scroll;
    void *skillIcon;
    if (!scroll) {
        return 1;
    }
    if ((g_DialogTextLayer & g_DialogWindowLayer) < 0) {
        if (g_DialogOutline) {
            int y, x;
            for (y = -1; y < 2; y++) {
                for (x = -1; x < 2; x++) {
                    if (x || y) {
                        Text_DrawFormatted(task->baseX + (float)(x * 2), task->baseY + (float)(y * 2), task->baseScaleX,
                            task->baseScaleY, scroll->width, scroll->height, scroll->fadeSpan << 8,
                            scroll->charDelay << 8, scroll->position, TASK_WRAP, TASK_TEXT, scroll->align | 0x40,
                            (unsigned int)task->u.c.a << 24, 0, task->frame, mobLayout->layer, task->priority, 0, 0);
                    }
                }
            }
        }
        Text_DrawFormatted(task->baseX, task->baseY, task->baseScaleX, task->baseScaleY, scroll->width, scroll->height,
            scroll->fadeSpan << 8, scroll->charDelay << 8, scroll->position, TASK_WRAP, TASK_TEXT, scroll->align | 0x80,
            task->u.color, 0, task->frame, mobLayout->layer, task->priority, 0, 0);
    } else {
        int layer;
        if (g_DialogTextLayer < g_DialogWindowLayer) {
            layer = g_DialogWindowLayer;
        } else {
            layer = g_DialogTextLayer;
        }
        Text_DrawFormatted(task->baseX, task->baseY, task->baseScaleX, task->baseScaleY, scroll->width, scroll->height,
            scroll->fadeSpan << 8, scroll->charDelay << 8, scroll->position, TASK_WRAP, TASK_TEXT, scroll->align | 0x80,
            task->u.color, 0, task->frame, layer + 1, task->priority, 0, 0);
    }
    skillIcon = (void *)SkillIcon_Get();
    if (skillIcon) {
        SkillIcon_RequestFromDialog((SkillIcon *)skillIcon);
    }
    return 1;
}
