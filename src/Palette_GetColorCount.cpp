#include "game/palette_funcs.h"

int Palette_GetColorCount(int t)
{
    switch (t) {
    case 0:
        return 0x10;
    case 1:
        return 0x10;
    case 2:
        return 0x100;
    case 3:
        return 0x100;
    }
    return 0;
}
