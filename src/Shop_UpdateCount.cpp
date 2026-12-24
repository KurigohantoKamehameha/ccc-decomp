#include "game/save.h"
#include "game/shop.h"
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };


extern "C" {
int Shop_GetSoldOutFlag(int, int);
int MenuInput_IsUpRepeat(int);
int MenuInput_IsLeftRepeat(int);
int MenuInput_IsDownRepeat(int);
int MenuInput_IsRightRepeat(int);
int Se_Play(int);
void Shop_SetParam(void *, ShopParams *);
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
                    Se_Play(7);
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
                    Se_Play(7);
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
