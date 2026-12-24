#include "game/menu_groups.h"
#include "game/flag_funcs.h"
#include "game/info_matrix_ex_funcs.h"

extern "C" {
int InfoMatrixEx_SelectAvailableGroup(MenuGroups *groups, int id, int index)
{
    int i;
    if (id < 0 || id >= 27 || index < 0)
        return 0;
    for (i = 0; i < 16; ++i) {
        if (groups->data.ids[0][i] == id && Flag_Get(groups->enabled[0]) && !Flag_Get(groups->blocked[0])) {
            int selected = 1;
            groups->selected[0] = selected;
            return selected;
        }
        if (groups->data.ids[1][i] == id && Flag_Get(groups->enabled[1]) && !Flag_Get(groups->blocked[1])) {
            int selected = 1;
            groups->selected[1] = selected;
            return selected;
        }
        if (groups->data.ids[2][i] == id && Flag_Get(groups->enabled[2]) && !Flag_Get(groups->blocked[2])) {
            int selected = 1;
            groups->selected[2] = selected;
            return selected;
        }
        if (groups->data.ids[3][i] == id && Flag_Get(groups->enabled[3]) && !Flag_Get(groups->blocked[3])) {
            int selected = 1;
            groups->selected[3] = selected;
            return selected;
        }
        if (groups->data.ids[4][i] == id && Flag_Get(groups->enabled[4]) && !Flag_Get(groups->blocked[4])) {
            int selected = 1;
            groups->selected[4] = selected;
            return selected;
        }
        if (groups->data.ids[5][i] == id && Flag_Get(groups->enabled[5]) && !Flag_Get(groups->blocked[5])) {
            int selected = 1;
            groups->selected[5] = selected;
            return selected;
        }
    }
    return 0;
}
}
