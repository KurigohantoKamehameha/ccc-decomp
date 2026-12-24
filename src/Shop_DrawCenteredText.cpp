#include "game/funcs.h"
#include "game/layout.h"
struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
struct Size { float w; float h; };
struct Pick { int pad[2]; int side; };
struct Shop { char pad[0x2A0]; Layout layout; char pad2[0x9C4]; Pick pick; char pad3[0xD24 - 0xCD0]; char chunk[1]; };
extern "C" const char *g_ShopCenteredTextFont01Part;
extern "C" const char *g_ShopCenteredTextFont02Part;
extern "C" const char *g_ShopFont03Part;
extern "C" float g_LayoutTextOffsetY;
extern "C" Size g_LayoutTextScale;
extern "C" int Text_MeasureExpanded(const char *, int);
extern "C" void Layout_DrawTextNamed(Layout *, const char *, const Size *, const char *, const Point *, int, unsigned int, unsigned int, unsigned char);
extern "C" void Shop_DrawCenteredText(Shop *shop)
{
    Pick *pick = &shop->pick;
    Point offset(0.0f, 0.0f);
const char *text = (const char *)(Chunk_Find((int *)(shop->chunk), 7));
    offset.x = -(Text_MeasureExpanded(text, -1) * g_LayoutTextOffsetY);
    Layout_DrawTextNamed(&shop->layout, g_ShopCenteredTextFont01Part, &g_LayoutTextScale, text, &offset, 0, 3, 0xFFFFFFFF, 0);
    text = (const char *)(Chunk_Find((int *)(shop->chunk), 9));
    offset.x = -(Text_MeasureExpanded(text, -1) * g_LayoutTextOffsetY);
    Layout_DrawTextNamed(&shop->layout, g_ShopFont03Part, &g_LayoutTextScale, text, &offset, 0, 3, pick->side == 1 ? 0xFF48300D : 0xFFA3B33E, 1);
    text = (const char *)(Chunk_Find((int *)(shop->chunk), 8));
    Layout_DrawTextNamed(&shop->layout, g_ShopCenteredTextFont02Part, &g_LayoutTextScale, text, &offset, 0, 3, pick->side == 0 ? 0xFF48300D : 0xFFA3B33E, 1);
}
