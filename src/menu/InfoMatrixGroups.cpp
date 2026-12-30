#include "game/menu_groups.h"
#include "game/flag_funcs.h"
#include "game/info_mat_pop_funcs.h"
#include "game/info_matrix_groups_funcs.h"
#include "game/info_matrix_rules_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

void *InfoMatrixGroups_Ctor(void *memory)
{
    MenuGroups *groups = (MenuGroups *)memory;
    groups->f8C = 0;
    groups->flagCount = 0;
    groups->pulse = 0.0f;
    groups->pulseStep = 0.0f;
    InfoMatrixRules_Ctor(&groups->data);
    memset(groups->enabled, -1, sizeof(groups->enabled));
    memset(groups->related, -1, sizeof(groups->related));
    memset(groups->blocked, -1, sizeof(groups->blocked));
    memset(groups->slots, -1, sizeof(groups->slots));
    memset(groups->flags, -1, sizeof(groups->flags));
    groups->f48 = -1;
    float step = 12.75f;
    groups->pulse = 255.0f;
    groups->pulseStep = -step;
    return memory;
}

void InfoMatrixGroups_Dtor(int groups, int mode)
{
    if (groups == 0) {
        return;
    }
    InfoMatrixRules_Dtor((void *)(groups + 548), 2);
    if ((mode & 1) == 0) {
        return;
    }
    Mem_Free((void *)(groups));
}

void InfoMatrixGroups_MarkSeen(MenuGroups *menuGroups)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (Flag_Get(menuGroups->enabled[i]))
            Flag_Set(menuGroups->related[i], 1);
    }
    if (menuGroups->selected[5])
        Flag_Set(menuGroups->f48, 1);
    menuGroups->f48 = -1;
    memset(menuGroups->flags, -1, sizeof(menuGroups->flags));
    menuGroups->flagCount = 0;
    int j = 0;
    do {
        menuGroups->selected[j++] = 0;
    } while (j < 6);
}

struct G {
    int f0[6], f18[6], f30[6];
    int lastFlag;
    int p4C[16];
    int f8C;
    int f90[96];
    int flagCount;
    char p214[0x14];
    signed char tbl[6][16];

    void Add(int k, int *b)
    {
        if (Flag_Get(f0[k]) && !Flag_Get(b[k])) {
            f18[k] = b[k];
            f8C++;
        }
        f30[k] = b[k];
    }

    void Copy(int k, int *n)
    {
        for (int i = 0; i < 16; i++) {
            int c = tbl[k][i];
            if (c < 0)
                break;
            f90[(*n)++] = c;
        }
    }
};

void InfoMatrixGroups_Setup(MenuGroups *groups, int *heads, int *table, int chara)
{
    groups->f8C = 0;
    for (int i = 0; i < 6; i++)
        ((G *)groups)->f0[i] = heads[i];
    ((G *)groups)->Add(0, table);
    ((G *)groups)->Add(1, table);
    ((G *)groups)->Add(2, table);
    ((G *)groups)->Add(3, table);
    ((G *)groups)->Add(4, table);
    ((G *)groups)->Add(5, table);
    groups->flagCount = 0;
    ((G *)groups)->lastFlag = -1;
    if (InfoMatPop_GetLastFlag(InfoMatPop_IndexToId(chara), (unsigned int *)(&((G *)groups)->lastFlag)) &&
        !Flag_Get(((G *)groups)->lastFlag)) {
        ((G *)groups)->Copy(0, &((G *)groups)->flagCount);
        ((G *)groups)->Copy(1, &((G *)groups)->flagCount);
        ((G *)groups)->Copy(2, &((G *)groups)->flagCount);
        ((G *)groups)->Copy(3, &((G *)groups)->flagCount);
        ((G *)groups)->Copy(4, &((G *)groups)->flagCount);
        ((G *)groups)->Copy(5, &((G *)groups)->flagCount);
    }
}
