#include "game/byte_flag.h"
#include "game/save.h"
#include "game/shop.h"
#include "game/menu_input_funcs.h"
#include "game/se_funcs.h"
#include "game/shop_funcs.h"
#include "game/se_ids.h"

extern "C" {
void Shop_UpdateCount(Shop *s, int have, int price, int x, int y)
{
    ShopParams st = s->params;
    int max = 1;
    if (st.selling == 0) {
        max = 99 - have;
        if (Shop_GetSoldOutFlag(x, y) >= 0)
            max = 1;
    } else if (st.selling == 1)
        max = have;
    if (max != 1) {
        int d = 0;
        if (MenuInput_IsUpRepeat(0))
            d = 1;
        else if (MenuInput_IsLeftRepeat(0))
            d = 10;
        else if (MenuInput_IsDownRepeat(0))
            d = -1;
        else if (MenuInput_IsRightRepeat(0))
            d = -10;
        if (d > 0) {
            int n = st.quantity + d;
            st.quantity = n;
            int cost = price * st.quantity;
            int left = 0;
            if (st.selling == 0)
                left = g_Save.money - cost;
            if (max < n || left < 0) {
                st.quantity = max;
                if (!s->limitBuzzed) {
                    Se_Play(SE_REFUSED);
                    s->limitBuzzed = 1;
                }
            } else {
                Se_Play(0x1BB);
                s->limitBuzzed = 0;
            }
        } else if (d < 0) {
            int n = st.quantity + d;
            st.quantity = n;
            if (n <= 0) {
                st.quantity = 1;
                if (!s->limitBuzzed) {
                    Se_Play(SE_REFUSED);
                    s->limitBuzzed = 1;
                }
            } else {
                Se_Play(0x1BB);
                s->limitBuzzed = 0;
            }
        }
        Shop_SetParam(((char *)&s->state), &st);
    }
}
}
