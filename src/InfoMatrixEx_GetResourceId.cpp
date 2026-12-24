#include "game/info_matrix.h"
#include "game/info_matrix_ex_funcs.h"
#include "game/info_matrix_funcs.h"

extern "C" {
int InfoMatrixEx_GetResourceId(InfoMatrix *menu, int index)
{
    int first = InfoMatrix_CheckRule((MenuGroupData *)menu->rules, 4, index);
    int second = InfoMatrix_CheckRule((MenuGroupData *)menu->rules, 5, index);
    int image = 0x13D0019;
    if (first || second) {
        switch (index) {
        case 0:
            image = 0x13D001D;
            break;
        case 1:
            image = 0x13D001E;
            break;
        case 2:
            if (first)
                image = 0x13D001A;
            else if (second)
                image = 0x13D001D;
            break;
        case 3:
            if (first)
                image = 0x13D001F;
            else if (second)
                image = 0x13D001D;
            break;
        case 4:
            image = 0x13D001E;
            break;
        case 5:
            image = 0x13D0020;
            break;
        case 6:
            image = 0x13D001B;
            break;
        case 7:
            image = 0x13D001C;
            break;
        }
    }
    return image;
}
}
