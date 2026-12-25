#include "game/costume_color_funcs.h"

extern "C" {
int CostumeColor_GetRgb(int index, float *red, float *green, float *blue)
{
    switch (index) {
    case 1:
        *red = 200.0f;
        *green = 30.0f;
        *blue = 37.0f;
        return 1;
    case 2:
        *red = 214.0f;
        *green = 140.0f;
        *blue = 32.0f;
        return 1;
    case 3:
        *red = 208.0f;
        *green = 202.0f;
        *blue = 31.0f;
        return 1;
    case 4:
        *red = 18.0f;
        *green = 202.0f;
        *blue = 97.0f;
        return 1;
    case 5:
        *red = 0.0f;
        *green = 111.0f;
        *blue = 21.0f;
        return 1;
    case 6:
        *red = 0.0f;
        *green = 114.0f;
        *blue = 161.0f;
        return 1;
    case 7:
        *red = 81.0f;
        *green = 118.0f;
        *blue = 200.0f;
        return 1;
    case 8:
        *red = 146.0f;
        *green = 7.0f;
        *blue = 143.0f;
        return 1;
    case 9:
        *red = 255.0f;
        *green = 165.0f;
        *blue = 165.0f;
        return 1;
    case 10:
        *red = 127.0f;
        *green = 68.0f;
        *blue = 36.0f;
        return 1;
    case 11:
        *red = 236.0f;
        *green = 236.0f;
        *blue = 236.0f;
        return 1;
    case 12:
        *red = 45.0f;
        *green = 45.0f;
        *blue = 45.0f;
        return 1;
    }
    return 0;
}
}
