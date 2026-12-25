#include "game/dialog_box_funcs.h"
#include "game/dialog_globals.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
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

void DialogBox_SetFrameLayer(int param_1)
{
    int iVar1;
    g_DialogWindowLayer = param_1;
    if (param_1 <= (1 - 1)) {
        iVar1 = (int)LayoutRes_Get(0x34, 0);
        if (iVar1 != 0) {
            *((unsigned int *)(iVar1 + 0xd0)) = 0;
        }
        iVar1 = (int)LayoutRes_Get(0x35, 0);
        if (iVar1 != 0) {
            *((unsigned int *)(iVar1 + 0xd0)) = 0;
        }
    } else {
        iVar1 = (int)LayoutRes_Get(0x34, 1);
        if (iVar1 != 0) {
            *((int *)(iVar1 + 0xd0)) = param_1;
        }
        iVar1 = (int)LayoutRes_Get(0x35, 1);
        if (iVar1 != 0) {
            *((int *)(iVar1 + 0xd0)) = param_1;
        }
    }
    return;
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
