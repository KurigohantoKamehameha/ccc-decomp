#include "game/info_matrix_funcs.h"

bool InfoMatrix_GetNameImage(int a, int i, int *part, int *w)
{
    if (i < 0)
        return 0;
    switch (i) {
    case 0:
    case 1:
        *part = 0x13D008E;
        *w = 0x6D;
        return 1;
    case 2:
    case 3:
        *part = 0x13D0065;
        *w = 0x60;
        return 1;
    case 4:
    case 5:
        *part = 0x13D0058;
        *w = 0x53;
        return 1;
    case 6:
    case 7:
        *part = 0x13D0053;
        *w = 0x46;
        return 1;
    case 8:
    case 9:
        *part = 0x13D0059;
        *w = 0x53;
        return 1;
    case 10:
    case 11:
        *part = 0x13D0096;
        *w = 0xB0;
        return 1;
    case 12:
    case 13:
        *part = 0x13D005A;
        *w = 0x53;
        return 1;
    case 14:
    case 15:
        *part = 0x13D008F;
        *w = 0x6D;
        return 1;
    case 16:
    case 17:
        *part = 0x13D0066;
        *w = 0x60;
        return 1;
    case 18:
    case 19:
        *part = 0x13D006C;
        *w = 0x7A;
        return 1;
    case 20:
    case 21:
        *part = 0x13D0067;
        *w = 0x60;
        return 1;
    case 22:
    case 23:
        *part = 0x13D005B;
        *w = 0x53;
        return 1;
    case 24:
    case 25:
        *part = 0x13D0090;
        *w = 0x6D;
        return 1;
    case 26:
    case 27:
        *part = 0x13D0093;
        *w = 0x7A;
        return 1;
    case 28:
    case 29:
        *part = 0x13D004C;
        *w = 0x39;
        return 1;
    case 30:
    case 31:
        *part = 0x13D0091;
        *w = 0x6D;
        return 1;
    case 32:
    case 33:
        *part = 0x13D0068;
        *w = 0x60;
        return 1;
    case 35:
        *part = 0x13D005C;
        *w = 0x53;
        return 1;
    case 34:
        *part = 0x13D005D;
        *w = 0x53;
        return 1;
    case 36:
    case 37:
        *part = 0x13D005E;
        *w = 0x53;
        return 1;
    case 38:
    case 39:
        *part = 0x13D0069;
        *w = 0x60;
        return 1;
    case 40:
    case 41:
        *part = 0x13D0092;
        *w = 0x6D;
        return 1;
    case 42:
    case 43:
        *part = 0x13D0094;
        *w = 0x7A;
        return 1;
    case 44:
    case 45:
        *part = 0x13D0054;
        *w = 0x46;
        return 1;
    case 46:
    case 47:
        *part = 0x13D008D;
        *w = 0x60;
        return 1;
    case 48:
        *part = 0x13D0052;
        *w = 0x46;
        return 1;
    }
    return 0;
}
