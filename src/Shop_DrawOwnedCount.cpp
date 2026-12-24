#include "game/layout.h"
#include "game/shop.h"
#include "game/vec_copy.h"
#include "game/equip_funcs.h"
#include "game/number_funcs.h"
#include "game/shop_funcs.h"
#include "game/item_funcs.h"
#include "game/selection_parts.h"

union Color {
    int word;
    unsigned char rgba[4];
};

extern "C" {
struct St {
    int mode;
    int a[3];
    int row, top;
};

struct Item {
    int id, kind;
};

extern const char Shop_UpdateItemList_method[1], Shop_UpdateEquipList_method[1];
extern const char *g_ShopSharNo0106Part;
extern const float g_DigitWidth;
extern const float g_SmallDigitWidth, D_089B85DC;
extern const int g_ShopDigitImages[10];
int Shop_IsState(void *, const char *);
void Layout_GetPartPos(Layout *, void *, Pos2W *);
Color Layout_GetPartColorNamed(Layout *, const char *);

inline Pos2W Size()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

void Shop_DrawOwnedCount(Shop *shop)
{
    Pos2W size;
    St *st = ((St *)&shop->params);
    int idx = st->row + st->top;
    int number = 0;
    int a = Shop_IsState(((char *)&shop->state), Shop_UpdateItemList_method);
    int b = Shop_IsState(((char *)&shop->state), Shop_UpdateEquipList_method);
    if (st->mode == 0) {
        if (a) {
            Item *it = (Item *)Shop_GetItemAt(shop, idx);
            int id = -1, kind = -1;
            if (it) {
                id = it->id;
                kind = it->kind;
            }
            Item_FindOwned(id, kind, (const Entry **)&it, &number);
        } else if (b) {
            Item *it = (Item *)Shop_GetEquipAt(shop, idx);
            int id = -1, kind = -1;
            if (it) {
                id = it->id;
                kind = it->kind;
            }
            Equip_FindOwned(id, kind, (const EquipParam **)&it, &number);
        }
    } else if (st->mode == 1) {
        if (a) {
            Item *it = 0;
            Item_GetOwned(idx, (const ItemParam **)&it, &number);
        } else if (b) {
            Item *it = 0;
            Equip_GetOwned(idx, (const EquipParam **)&it, (int)&number);
        }
    }
    Layout *lay = &shop->listLayout;
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, (void *)Layout_FindPart(lay, (int)g_ShopSharNo0106Part), &pos);
    pos.x += g_DigitWidth;
    pos.x += 3.0f;
    pos.y -= 2.0f;
    Color c = Layout_GetPartColorNamed(lay, g_ShopSharNo0106Part);
    Number_DrawEx((int *)g_ShopDigitImages, (Vec2A *)(&(size = Size())), (Vec2A *)&pos, number, 1, 1, c.word, 1, 15, 0, 0);
}
}
