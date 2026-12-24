#include "game/menu_groups.h"
#include "game/info_mat_pop_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/info_matrix_groups_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
void InfoMatrix_InitGroups(MenuGroups *groups, int id, const MenuGroupData *data)
{
    int i;
    memset(groups->enabled, -1, sizeof(groups->enabled));
    memset(groups->related, -1, sizeof(groups->related));
    memset(groups->blocked, -1, sizeof(groups->blocked));
    memset(groups->slots, -1, sizeof(groups->slots));
    for (i = 0; i < 6; ++i)
        groups->selected[i] = 0;
    InfoMatrixGroups_MarkSeen(groups);
    groups->data = *data;
    int first[6] = {-1};
    int second[6] = {-1};
    if (InfoMatPop_GetFlagTables(id, (unsigned int *)first, (unsigned int *)second)) {
        InfoMatrixGroups_Setup(groups, first, second, id);
    }
}
}
