#include "game/field_model_funcs.h"
#include "game/mem_funcs.h"
#include "game/prop_table_funcs.h"

extern int g_PropModels;
extern int g_PropCount;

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
                FieldModel_Delete(*((int **)(((int)g_PropModels) + iVar1)));
                iVar2 = iVar2 + 1;
                iVar1 = iVar1 + 4;
            } while (iVar2 < g_PropCount);
        }
        Mem_FreeHeap3(g_PropModels);
        g_PropModels = (void *)0x0;
        g_PropCount = 0;
    }
    return;
}
