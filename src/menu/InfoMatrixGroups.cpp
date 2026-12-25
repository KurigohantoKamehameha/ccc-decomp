#include "game/flag_funcs.h"
#include "game/info_mat_pop_funcs.h"
#include "game/info_matrix_groups_funcs.h"
#include "game/info_matrix_rules_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

void *InfoMatrixGroups_Ctor(void *arg0)
{
    float new_var;
    *((int *)(((signed char *)arg0) + 0x8C)) = 0;
    *((int *)(((signed char *)arg0) + 0x210)) = 0;
    *((float *)(((signed char *)arg0) + 0x214)) = 0.0f;
    *((float *)(((signed char *)arg0) + 0x218)) = 0.0f;
    InfoMatrixRules_Ctor((void *)(((signed char *)arg0) + 0x224));
    memset(arg0, -1, 0x18);
    memset((void *)(((signed char *)arg0) + 0x18), -1, 0x18);
    memset((void *)(((signed char *)arg0) + 0x30), -1, 0x18);
    memset((void *)(((signed char *)arg0) - -0x4C), -1, 0x40);
    memset((void *)(((signed char *)arg0) + 0x90), -1, 0x180);
    new_var = 12.75f;
    *((int *)(((signed char *)arg0) + 0x48)) = -1;
    *((float *)(((signed char *)arg0) + 0x214)) = 255.0f;
    *((float *)(((signed char *)arg0) + 0x218)) = (float)(-new_var);
    return arg0;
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
    int var_a0;
    int var_s2;
    unsigned char *var_a1;
    unsigned char *var_s1;

    var_s2 = 0;
    var_s1 = (unsigned char *)menuGroups;
    do {
        if (Flag_Get((*(int *)((char *)var_s1 + 0))) != 0) {
            Flag_Set((*(int *)((char *)var_s1 + 0x18)), 1);
        }
        var_s2 += 1;
        var_s1 = (unsigned char *)(signed char *)((signed char *)var_s1 + 4);
    } while (var_s2 < 5);
    if ((*(unsigned char *)((char *)((unsigned char *)menuGroups) + 0x221)) != 0) {
        Flag_Set((*(int *)((char *)((unsigned char *)menuGroups) + 0x48)), 1);
    }
    (*(int *)((char *)((unsigned char *)menuGroups) + 0x48)) = -1;
    memset(((signed char *)((signed char *)((unsigned char *)menuGroups) + 0x90)), -1, 0x180);
    (*(int *)((char *)((unsigned char *)menuGroups) + 0x210)) = 0;
    var_a0 = 0;
    var_a1 = (unsigned char *)menuGroups;
    do {
        var_a1 = ((unsigned char *)menuGroups) + var_a0;
        var_a0 += 1;
        (*(signed char *)((char *)var_a1 + 0x21C)) = 0;
    } while (var_a0 < 6);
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
