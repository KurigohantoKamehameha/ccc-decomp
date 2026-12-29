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

void InfoMatrixGroups_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    InfoMatrixRules_Dtor((void *)(p0 + 548), 2);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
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

void InfoMatrixGroups_Setup(MenuGroups *g, int *a, int *b, int id)
{
    ((G *)g)->f8C = 0;
    for (int i = 0; i < 6; i++)
        ((G *)g)->f0[i] = a[i];
    ((G *)g)->Add(0, b);
    ((G *)g)->Add(1, b);
    ((G *)g)->Add(2, b);
    ((G *)g)->Add(3, b);
    ((G *)g)->Add(4, b);
    ((G *)g)->Add(5, b);
    ((G *)g)->flagCount = 0;
    ((G *)g)->lastFlag = -1;
    if (InfoMatPop_GetLastFlag(InfoMatPop_IndexToId(id), (unsigned int *)(&((G *)g)->lastFlag)) &&
        !Flag_Get(((G *)g)->lastFlag)) {
        ((G *)g)->Copy(0, &((G *)g)->flagCount);
        ((G *)g)->Copy(1, &((G *)g)->flagCount);
        ((G *)g)->Copy(2, &((G *)g)->flagCount);
        ((G *)g)->Copy(3, &((G *)g)->flagCount);
        ((G *)g)->Copy(4, &((G *)g)->flagCount);
        ((G *)g)->Copy(5, &((G *)g)->flagCount);
    }
}
