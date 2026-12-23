#include "game/vec.h"

namespace {

struct __attribute__((aligned(16))) DigitSize {
    float width;
    float height;
};


}

extern "C" const int D_089BA4B8[10];
extern "C" const float D_089B85D8;
extern "C" const float D_089B85DC;
extern "C" void func_08894350(const int *, const DigitSize *, const Vec2 *,
                             int, int, int, int, int, int, unsigned char, int);

static inline DigitSize CounterDigitSize()
{
    DigitSize size;
    size.width = D_089B85D8;
    size.height = D_089B85DC;
    return size;
}

extern "C" void Shop_DrawCounter(void *, const Vec2 *position, int number, int layer)
{
    if (number >= 0) {
        DigitSize size = CounterDigitSize();
        func_08894350(D_089BA4B8, &size, position, number, 3, 1, layer, 1, 15, 1, 0);
    }
}
