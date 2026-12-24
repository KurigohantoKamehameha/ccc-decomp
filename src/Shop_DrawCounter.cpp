#include "game/vec.h"
#include "game/number_funcs.h"
#include "game/shop_funcs.h"

namespace {

struct __attribute__((aligned(16))) DigitSize {
    float width;
    float height;
};

} // namespace

extern "C" const int g_ShopDigitImages[10];
extern "C" const float g_SmallDigitWidth;
extern "C" const float D_089B85DC;

static inline DigitSize CounterDigitSize()
{
    DigitSize size;
    size.width = g_SmallDigitWidth;
    size.height = D_089B85DC;
    return size;
}

void Shop_DrawCounter(void *, const Vec2 *position, int number, int layer)
{
    if (number >= 0) {
        DigitSize size = CounterDigitSize();
        Number_DrawEx((int *)g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)position, number, 3, 1, layer, 1, 15, 1, 0);
    }
}
