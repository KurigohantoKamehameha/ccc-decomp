#include "game/layout.h"
#include "game/shop.h"
#include "game/vec_copy.h"
#include "game/chunk_funcs.h"
#include "game/shop_funcs.h"
#include "game/text_funcs.h"
#include "game/layout_globals.h"

struct Pick {
    int pad[2];
    int side;
};

extern "C" const char *g_ShopCenteredTextFont01Part;
extern "C" const char *g_ShopCenteredTextFont02Part;
extern "C" const char *g_ShopFont03Part;
extern "C" void Layout_DrawTextNamed(
    Layout *, const char *, const Size2 *, const char *, const Pos2 *, int, unsigned int, unsigned int, unsigned char);

void Shop_DrawCenteredText(Shop *shop)
{
    Pick *pick = ((Pick *)&shop->params);
    Pos2 offset(0.0f, 0.0f);
    const char *text = (const char *)(Chunk_Find((int *)(((char *)&shop->text)), 7));
    offset.x = -(Text_MeasureExpanded((unsigned char *)text, -1) * g_LayoutTextOffsetY);
    Layout_DrawTextNamed(
        &shop->listLayout, g_ShopCenteredTextFont01Part, (const Size2 *)&g_LayoutTextScale, text, &offset, 0, 3, 0xFFFFFFFF, 0);
    text = (const char *)(Chunk_Find((int *)(((char *)&shop->text)), 9));
    offset.x = -(Text_MeasureExpanded((unsigned char *)text, -1) * g_LayoutTextOffsetY);
    Layout_DrawTextNamed(&shop->listLayout, g_ShopFont03Part, (const Size2 *)&g_LayoutTextScale, text, &offset, 0, 3,
        pick->side == 1 ? 0xFF48300D : 0xFFA3B33E, 1);
    text = (const char *)(Chunk_Find((int *)(((char *)&shop->text)), 8));
    Layout_DrawTextNamed(&shop->listLayout, g_ShopCenteredTextFont02Part, (const Size2 *)&g_LayoutTextScale, text, &offset, 0, 3,
        pick->side == 0 ? 0xFF48300D : 0xFFA3B33E, 1);
}
