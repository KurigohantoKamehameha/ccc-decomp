#include "game/layout_funcs.h"

struct ShopPrice {
    char pad0[0x2A0];
    Layout layout;
    char pad300[0xACC];
    int kind;
};
extern "C" const char *D_08A28FDC;
extern "C" void Shop_SetModeImage(ShopPrice *s)
{
    Layout *l = &s->layout;
    if (s->kind == 0) {
        Layout_SetPartNamed(l, D_08A28FDC, 0x1300007);
        return;
    }
    Layout_SetPartNamed(l, D_08A28FDC, 0x1300008);
}
