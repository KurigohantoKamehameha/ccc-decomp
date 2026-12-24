#include "game/palette.h"
#include "game/palette_funcs.h"

extern "C" {
int Palette_GetKind(Palette *h)
{
    int r = -1;
    if (h) {
        if (h->count == 0x10) {
            switch (h->format) {
            case 0:
            case 1:
            case 2:
                r = 0;
                break;
            case 3:
                r = 1;
                break;
            }
        } else if (h->count == 0x100) {
            switch (h->format) {
            case 0:
            case 1:
            case 2:
                r = 2;
                break;
            case 3:
                r = 3;
                break;
            }
        }
    }
    return r;
}
}
