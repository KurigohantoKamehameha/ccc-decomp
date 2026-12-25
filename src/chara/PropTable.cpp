#include "game/field_model_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/prop_table_funcs.h"
#include "game/prop_table_globals.h"
#include "game/save.h"

extern "C" {
extern char D_08A201E0[];
}

struct S1;

struct S1 {
    int props[1];
};

int PropTable_Get(int p0)
{
    if (((S1 *)g_PropModels) == 0) {
        return 0;
    }
    return ((S1 *)g_PropModels)->props[p0];
}

int PropTable_Create(int arg0)
{
    int temp_s1;
    int new_var2;
    unsigned char new_var;
    int temp_v0;
    new_var = 4;
    if (arg0 != 0) {
        temp_s1 = arg0 * new_var;
        temp_v0 = (int)(Mem_NewArray(temp_s1));
        g_PropModels = (char **)temp_v0;
        new_var2 = temp_v0;
        if (new_var2 != 0) {
            memset((void *)new_var2, 0, temp_s1);
            g_PropCount = arg0;
            return 1;
        }
        return 0;
    }
    return 1;
}

void PropTable_Destroy(void)
{
    int iVar1;
    int iVar2;
    if (g_PropModels != ((void *)0x0)) {
        iVar2 = 0;
        if (!g_PropCount) {
        }
        iVar1 = 0;
        if (iVar2 < g_PropCount) {
            do {
                FieldModel_Delete((FieldModel *)(*((int **)(((int)g_PropModels) + iVar1))));
                iVar2 = iVar2 + 1;
                iVar1 = iVar1 + 4;
            } while (iVar2 < g_PropCount);
        }
        Mem_FreeHeap3(g_PropModels);
        g_PropModels = 0x0;
        g_PropCount = 0;
    }
    return;
}

int PropTable_Load(int id, int slot, int a, int b)
{
    char buf[0x100];
    sprintf(buf, D_08A201E0, g_GameState.area, id);
    g_PropModels[slot] = FieldModel_New(buf, a, b, 0, 0.1f);
    if (g_PropModels[slot] == 0)
        return 0;
    strcpy(g_PropModels[slot] + 4, buf);
    return 1;
}

void PropTable_SetModelLoop(int p0, int p1)
{
    int r0 = PropTable_Get(p0);
    if (r0 == 0) {
        return;
    }
    FieldModel_SetLoop((int *)r0, p1);
    return;
}
