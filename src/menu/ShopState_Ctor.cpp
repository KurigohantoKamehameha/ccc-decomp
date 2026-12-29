#include "game/shop.h"
#include "game/state_of.h"
#include "game/libc_funcs.h"

extern "C" ScreenStateFunc Shop_NoState_method;

extern "C" StateOf<ShopParams> *ShopState_Ctor(StateOf<ShopParams> *s)
{
    s->state.current = Shop_NoState_method;
    s->state.previous = Shop_NoState_method;
    s->state.phase = 0;
    s->params.selling = 0;
    s->params.menuRow = 0;
    s->params.f8 = 0;
    s->params.fC = 0;
    s->params.scroll = 0;
    s->params.row = 0;
    s->params.quantity = 1;
    s->params.itemCategory = 0;
    s->params.itemId = 0;
    s->params.f24 = 0;
    s->params.f58 = 1;
    s->params.f59 = 0;
    s->params.f5A = 0;
    s->params.f5B = 0;
    s->params.f5C = 0;
    memset(s->params.list, 0, sizeof(s->params.list));
    return s;
}
