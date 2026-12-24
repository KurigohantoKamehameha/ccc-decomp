#include "game/info_matrix.h"
#include "game/info_matrix_ex_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/surface_funcs.h"
extern "C" {
extern const int g_InfoMatrixIconImages[12];

static inline int ImageIndex(int value, const int &minimum, const unsigned int &maximum)
{
    unsigned int index;
    if (value < minimum) {
        index = minimum;
    } else {
        index = (unsigned int)value > maximum ? maximum : (unsigned int)value;
    }
    return index;
}

void InfoMatrixEx_UpdateIcons(InfoMatrix *menu)
{
    int *selected = &menu->params.chara;
    int selection = *selected;
    int i;
    for (i = 0; i < 5; ++i) {
        Surface_SetResource(&menu->icons[i], 0x134004B);
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)menu->rules, 16, selection)) {
        int index = ImageIndex(menu->f1904[0], 0, 11);
        Surface_SetResource(&menu->icons[0], g_InfoMatrixIconImages[index]);
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)menu->rules, 17, selection)) {
        int index = ImageIndex(menu->f1904[1], 0, 11);
        Surface_SetResource(&menu->icons[1], g_InfoMatrixIconImages[index]);
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)menu->rules, 18, selection)) {
        int index = ImageIndex(menu->f1904[2], 0, 11);
        Surface_SetResource(&menu->icons[2], g_InfoMatrixIconImages[index]);
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)menu->rules, 19, selection)) {
        int index = ImageIndex(menu->f1904[3], 0, 11);
        Surface_SetResource(&menu->icons[3], g_InfoMatrixIconImages[index]);
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)menu->rules, 20, selection)) {
        int index = ImageIndex(menu->f1904[4], 0, 11);
        Surface_SetResource(&menu->icons[4], g_InfoMatrixIconImages[index]);
    }
}
}
