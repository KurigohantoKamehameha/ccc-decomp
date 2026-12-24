#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"

#ifdef __cplusplus
extern "C" {
#endif
int FixedPool_Return(int, void *);
extern int g_ScriptContext;
extern int g_FieldObjPool;

void FieldObj_Delete(void *arg0)
{
    (*(void **)((char *)(&g_ScriptContext) + 0x18)) = arg0;
    Script_Run((Script *)arg0);
    if (!((*(int *)((char *)arg0 + 0xEC)) & 2)) {
        DList_Remove(((void *)((signed char *)arg0 + 0x230)));
    }
    FixedPool_Return(g_FieldObjPool, arg0);
}

#ifdef __cplusplus
}
#endif
