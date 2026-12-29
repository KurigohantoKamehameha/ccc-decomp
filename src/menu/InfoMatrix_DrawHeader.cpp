#include "game/info_matrix.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/scroll_bar_funcs.h"
#include "game/gfx_funcs.h"
#include "game/text_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/text_globals.h"

struct __attribute__((aligned(16))) A2 : Vec2 {};

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

inline int V(const Color *self)
{
    return self->v;
}

extern "C" {
extern int g_InfoMatrixHeaderScaleReady, g_InfoMatrixHeaderSmallScaleReady, g_InfoMatrixHeaderTextSizeReady,
    g_InfoMatrixHeaderDigitSizeReady, g_InfoMatrixHeaderTallTextSizeReady;
extern Vec2 g_InfoMatrixHeaderScale, g_InfoMatrixHeaderSmallScale, g_InfoMatrixHeaderTextSize,
    g_InfoMatrixHeaderDigitSize, g_InfoMatrixHeaderTallTextSize;
void Layout_GetPartPos(Layout *, int, Vec2 *);
Color Layout_GetPartColorNamed(Layout *, const char *);
}

extern "C" int Layout_FindPart(Layout *layout, const char *name);

void InfoMatrix_DrawHeader(void *s, const char *t0, const char *t1, const char *n0, const char *n1)
{
    if (&((InfoMatrix *)s)->texts[0]) {
        if (!g_InfoMatrixHeaderScaleReady) {
            g_InfoMatrixHeaderScaleReady = 1;
            g_InfoMatrixHeaderScale.x = 1.0f;
            g_InfoMatrixHeaderScale.y = 1.0f;
        }
        if (!g_InfoMatrixHeaderSmallScaleReady) {
            g_InfoMatrixHeaderSmallScaleReady = 1;
            g_InfoMatrixHeaderSmallScale.x = 0.9f;
            g_InfoMatrixHeaderSmallScale.y = 0.9f;
        }
        if (!g_InfoMatrixHeaderTextSizeReady) {
            g_InfoMatrixHeaderTextSizeReady = 1;
            g_InfoMatrixHeaderTextSize.x = g_DefaultTextSize;
            g_InfoMatrixHeaderTextSize.y = g_DefaultTextSize + 4.0f;
        }
        if (!g_InfoMatrixHeaderDigitSizeReady) {
            g_InfoMatrixHeaderDigitSizeReady = 1;
            float x = g_InfoMatrixHeaderTextSize.x * g_InfoMatrixHeaderSmallScale.x, y = g_InfoMatrixHeaderTextSize.y;
            g_InfoMatrixHeaderDigitSize.x = x;
            g_InfoMatrixHeaderDigitSize.y = y;
        }
        if (!g_InfoMatrixHeaderTallTextSizeReady) {
            g_InfoMatrixHeaderTallTextSizeReady = 1;
            g_InfoMatrixHeaderTallTextSize.x = g_DefaultTextSize;
            g_InfoMatrixHeaderTallTextSize.y = g_DefaultTextSize + 12.0f;
        }
        A2 pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        Layout_GetPartPos(&((InfoMatrix *)s)->layout170, Layout_FindPart(&((InfoMatrix *)s)->layout170, n0), &pos);
        pos.x -= g_InfoMatrixHeaderTextSize.x * 0.5f;
        Color c, d;
        c = Layout_GetPartColorNamed(&((InfoMatrix *)s)->layout170, n0);
        Text_DrawFormattedVec(&pos, &g_InfoMatrixHeaderScale, &g_InfoMatrixHeaderTextSize, t0, 0x1C, V(&c), 1, 0xE, 0);
        InfoMatrixParams *sub = &(*(InfoMatrixParams *)&((InfoMatrix *)s)->params);
        Gfx_PushScissorRect(1, 0xE, 15.0f, 47.0f, 190.0f, 429.0f);
        Layout_GetPartPos(&((InfoMatrix *)s)->layout170, Layout_FindPart(&((InfoMatrix *)s)->layout170, n1), &pos);
        pos.x -= g_InfoMatrixHeaderTallTextSize.x * 0.5f;
        pos.y -= sub->scroll * g_InfoMatrixHeaderTallTextSize.y;
        c = Layout_GetPartColorNamed(&((InfoMatrix *)s)->layout170, n1);
        c.r = 0x3F;
        c.g = 0xDE;
        c.b = 0xBD;
        Text_DrawFormattedVec(
            &pos, &g_InfoMatrixHeaderScale, &g_InfoMatrixHeaderTallTextSize, t1, 0x1C, c.v, 1, 0xE, 0);
        ScrollBar_SetAlphaFromColor((ScrollBar *)(((char *)&((InfoMatrix *)s)->scrollBar)), V(&c));
        ScrollBar_Draw((ScrollBar *)(((char *)&((InfoMatrix *)s)->scrollBar)));
        Gfx_PushScreenScissor((void *)1, (void *)0xE);
    }
}
