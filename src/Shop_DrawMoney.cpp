#include "game/save.h"
#include "game/layout.h"
#include "game/shop.h"
#include "game/vec_copy.h"
#include "game/shop_funcs.h"
#include "game/number_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
extern const char *g_ShopSharNo0107Part;
extern const float g_DigitWidth;
extern const float g_SmallDigitWidth, D_089B85DC;
extern const int g_ShopDigitImages[10];

inline Pos2 Size()
{
    Pos2 r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

void Shop_DrawMoney(Shop *menu)
{
    Pos2 size;
    Layout *lay = (Layout *)((char *)&menu->listLayout);
    Pos2 pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, (int)(void *)Layout_FindPart(lay, g_ShopSharNo0107Part), (Vec2 *)&pos);
    pos.x -= 7.0f * g_DigitWidth + g_DigitWidth;
    pos.x -= 3.0f;
    pos.y -= 2.0f;
    LayoutColor c = Layout_GetPartColorNamed(lay, g_ShopSharNo0107Part);
    int money = g_Save.money;
    Number_DrawEx(
        (int *)g_ShopDigitImages, (Vec2A *)(&(size = Size())), (Vec2A *)&pos, money, 6, 1, c.word, 1, 15, 0, 0);
}
}
