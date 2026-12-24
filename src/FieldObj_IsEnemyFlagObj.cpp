#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"

extern "C" const char *D_08A29658;

int FieldObj_IsEnemyFlagObj(FieldObj *fieldObj)
{
    if (fieldObj) {
        const char *k = D_08A29658;
        if (strncmp(fieldObj->name2, k, strlen(k)) == 0)
            return 1;
    }
    return 0;
}
