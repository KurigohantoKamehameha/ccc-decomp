#include "game/ref.h"
#include "game/addr.h"
#include "game/field_model_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/prop_table_funcs.h"
#include "game/prop_table_globals.h"
#include "game/save.h"

struct S1;

struct S1 {
    int props[1];
};

FieldModel *PropTable_Get(int index)
{
    if (!g_PropModels)
        return 0;
    return (FieldModel *)g_PropModels[index];
}

int PropTable_Create(int count)
{
    if (count == 0)
        return 1;
    int size = count * sizeof(REF(char));
    g_PropModels = (REF(char) *)Mem_NewArray(size);
    if (g_PropModels == 0)
        return 0;
    memset(g_PropModels, 0, size);
    g_PropCount = count;
    return 1;
}

void PropTable_Destroy(void)
{
    if (g_PropModels) {
        for (int i = 0; i < g_PropCount; i++)
            FieldModel_Delete((FieldModel *)g_PropModels[i]);
        Mem_FreeHeap3(g_PropModels);
        g_PropModels = 0;
        g_PropCount = 0;
    }
}

int PropTable_Load(Addr name, int slot, int a, int b)
{
    char path[0x100];
    sprintf(path, "field_new/%03d/%s.psp.Im", g_GameState.area, name);
    g_PropModels[slot] = FieldModel_New(path, a, b, 0, 0.1f);
    if (g_PropModels[slot] == 0)
        return 0;
    strcpy(g_PropModels[slot] + 4, path);
    return 1;
}

void PropTable_SetModelLoop(int index, int loop)
{
    FieldModel *prop = PropTable_Get(index);
    if (!prop)
        return;
    FieldModel_SetLoop(prop, loop);
}
