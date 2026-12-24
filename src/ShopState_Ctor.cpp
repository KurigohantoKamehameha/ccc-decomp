#include "game/shop.h"
#include "game/state_of.h"

extern "C" MethodPtr D_089BA590;
extern "C" void *memset(void *, int, unsigned int);

extern "C" StateOf<ShopParams> *ShopState_Ctor(StateOf<ShopParams> *s) {
    s->state.current = D_089BA590;
    s->state.previous = D_089BA590;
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
