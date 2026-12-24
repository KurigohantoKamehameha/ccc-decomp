#include "game/palette_funcs.h"

void Palette_ToGray(void *a, void *b, int c)
{
    int n = Palette_GetColorCount((int)a);
    for (int i = 0; i < n; i++)
        Palette_ColorToGray((int)a, (int)b, (void *)c, i);
}
