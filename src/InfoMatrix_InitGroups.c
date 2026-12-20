#include "game/menu_groups.h"

extern void *memset(void *, int, unsigned int);
extern void func_0887DC5C(MenuGroups *);
extern int InfoMatPop_GetFlagTables(int, int *, int *);
extern void func_08885AF4(MenuGroups *, int *, int *, int);

void InfoMatrix_InitGroups(MenuGroups *groups, int id, const MenuGroupData *data)
{
    int i;
    memset(groups->enabled, -1, sizeof(groups->enabled));
    memset(groups->related, -1, sizeof(groups->related));
    memset(groups->blocked, -1, sizeof(groups->blocked));
    memset(groups->slots, -1, sizeof(groups->slots));
    for (i = 0; i < 6; ++i) groups->selected[i] = 0;
    func_0887DC5C(groups);
    groups->data = *data;
    int first[6] = { -1 };
    int second[6] = { -1 };
    if (InfoMatPop_GetFlagTables(id, first, second)) {
        func_08885AF4(groups, first, second, id);
    }
}
