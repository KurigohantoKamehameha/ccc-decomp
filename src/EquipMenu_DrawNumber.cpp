#include "game/vec.h"
#include "game/equip_menu_funcs.h"
#include "game/number_funcs.h"

namespace {
struct __attribute__((aligned(16))) DigitSize {
    float width;
    float height;

    DigitSize(float w, float h) : width(w), height(h) {}
};
} // namespace

extern "C" const int g_EquipDigitImages[10];

void EquipMenu_DrawNumber(void *, const Vec2 *position, int number, int layer)
{
    if (number >= 0) {
        static DigitSize size(12.0f, 16.0f);
        Number_DrawEx((int *)g_EquipDigitImages, (Vec2A *)&size, (Vec2A *)position, number, 3, 1, layer, 1, 15, 1, 0);
    }
}
