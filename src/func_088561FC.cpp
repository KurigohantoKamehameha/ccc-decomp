extern "C" {
#include "game/layout.h"

extern const int D_089B16C4[18];
unsigned char Layout_ShowPart(Layout *, int, unsigned char);
void Layout_SetPart(Layout *, int, int);

void func_088561FC(Layout *layout, unsigned int mask)
{
    int shown = 0;
    Layout_ShowPart(layout, 5, 0);
    Layout_ShowPart(layout, 6, 0);
    for (int i = 0; i < 18; ++i) {
        if (mask & (1u << i)) {
            int icon = D_089B16C4[i];
            if (icon != -1) {
                int part = shown + 5;
                int image = icon;
                Layout_SetPart(layout, part, image);
                Layout_ShowPart(layout, part, 1);
                if (++shown >= 2) break;
            }
        }
    }
}
}
