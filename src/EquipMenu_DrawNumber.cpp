#include "game/vec.h"

namespace {
struct __attribute__((aligned(16))) DigitSize {
    float width;
    float height;
    DigitSize(float w, float h) : width(w), height(h) {}
};
}
extern "C" const int D_089B5004[10];
extern "C" void Number_DrawEx(const int *, const DigitSize *, const Vec2 *,
                             int, int, int, int, int, int, unsigned char, int);
extern "C" void EquipMenu_DrawNumber(void *, const Vec2 *position, int number, int layer)
{
    if (number >= 0) {
        static DigitSize size(12.0f, 16.0f);
        Number_DrawEx(D_089B5004, &size, position, number, 3, 1, layer, 1, 15, 1, 0);
    }
}
