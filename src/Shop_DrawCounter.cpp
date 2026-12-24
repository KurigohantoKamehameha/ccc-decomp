#include "game/vec.h"

namespace {

struct __attribute__((aligned(16))) DigitSize {
    float width;
    float height;
};


}

extern "C" const int g_ShopDigitImages[10];
extern "C" const float g_SmallDigitWidth;
extern "C" const float D_089B85DC;
extern "C" void Number_DrawEx(const int *, const DigitSize *, const Vec2 *,
                             int, int, int, int, int, int, unsigned char, int);

static inline DigitSize CounterDigitSize()
{
    DigitSize size;
    size.width = g_SmallDigitWidth;
    size.height = D_089B85DC;
    return size;
}

extern "C" void Shop_DrawCounter(void *, const Vec2 *position, int number, int layer)
{
    if (number >= 0) {
        DigitSize size = CounterDigitSize();
        Number_DrawEx(g_ShopDigitImages, &size, position, number, 3, 1, layer, 1, 15, 1, 0);
    }
}
