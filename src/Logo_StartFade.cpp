#include "game/logo.h"
#include "game/logo_funcs.h"

void Logo_StartFade(Logo *logo, int p1, int p2, int p3)
{
    logo->fadeFrom = p1;
    logo->fadeTo = p2;
    logo->fadeTime = 0;
    logo->fadeLength = p3;
    logo->color = (((((((p1 << 24) >> 24) & 0xFF) << 24) | (((logo->color >> 16) & 0xFF) << 16)) |
                       (((logo->color >> 8) & 0xFF) << 8)) |
                   (logo->color & 0xFF));
}
