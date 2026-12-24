#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"
struct FieldObj;

#ifdef __cplusplus
extern "C" {
#endif
int FixedPool_Return(int, void *);
extern int g_ScriptContext;
extern int g_FieldObjPool;

void FieldObj_Delete(FieldObj *fieldObj)
{
    (*(void **)((char *)(&g_ScriptContext) + 0x18)) = fieldObj;
    Script_Run((Script *)fieldObj);
    if (!((*(int *)((char *)fieldObj + 0xEC)) & 2)) {
        DList_Remove(((void *)((signed char *)fieldObj + 0x230)));
    }
    FixedPool_Return(g_FieldObjPool, fieldObj);
}

#ifdef __cplusplus
}
#endif
