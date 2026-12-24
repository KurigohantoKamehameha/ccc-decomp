#include "game/script.h"
#include "game/d_list_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/fixed_pool_funcs.h"
#include "game/script_funcs.h"
#include "game/script_context_globals.h"
#include "game/field_obj_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldObj_Delete(FieldObj *fieldObj)
{
    (*(void **)((char *)(&g_ScriptContext) + 0x18)) = fieldObj;
    Script_Run((Script *)fieldObj);
    if (!((*(int *)((char *)fieldObj + 0xEC)) & 2)) {
        DList_Remove((DListNode *)(void *)((signed char *)fieldObj + 0x230));
    }
    FixedPool_Return((char *)g_FieldObjPool, (FileTask *)fieldObj);
}

#ifdef __cplusplus
}
#endif
