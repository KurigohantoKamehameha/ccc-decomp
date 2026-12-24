#include "game/funcs.h"
#include "game/protos.h"
extern "C" {

#include "game/menu_icons.h"

extern const int g_InfoMatrixIconImages[12];
extern int InfoMatrix_CheckRule(void *, int, int);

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

void InfoMatrixEx_UpdateIcons(IconMenu *menu)
{
    int *selected = &menu->selection;
    int selection = *selected;
    int i;
    for (i = 0; i < 5; ++i) {
        Surface_SetResource(&menu->icons[i], 0x134004B);
    }
    if (InfoMatrix_CheckRule(menu->records, 16, selection)) {
        int index = ImageIndex(menu->images[0], 0, 11);
        Surface_SetResource(&menu->icons[0], g_InfoMatrixIconImages[index]);
    }
    if (InfoMatrix_CheckRule(menu->records, 17, selection)) {
        int index = ImageIndex(menu->images[1], 0, 11);
        Surface_SetResource(&menu->icons[1], g_InfoMatrixIconImages[index]);
    }
    if (InfoMatrix_CheckRule(menu->records, 18, selection)) {
        int index = ImageIndex(menu->images[2], 0, 11);
        Surface_SetResource(&menu->icons[2], g_InfoMatrixIconImages[index]);
    }
    if (InfoMatrix_CheckRule(menu->records, 19, selection)) {
        int index = ImageIndex(menu->images[3], 0, 11);
        Surface_SetResource(&menu->icons[3], g_InfoMatrixIconImages[index]);
    }
    if (InfoMatrix_CheckRule(menu->records, 20, selection)) {
        int index = ImageIndex(menu->images[4], 0, 11);
        Surface_SetResource(&menu->icons[4], g_InfoMatrixIconImages[index]);
    }
}

}
