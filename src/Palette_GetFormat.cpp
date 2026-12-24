#include "game/palette.h"
#include "game/palette_funcs.h"

int Palette_GetFormat(Palette *h)
{
    int r = -1;
    if (h) {
        switch (h->format) {
        case 0:
            r = 1;
            break;
        case 1:
            r = 0;
            break;
        case 2:
            r = 2;
            break;
        case 3:
            r = 3;
            break;
        }
    }
    return r;
}
