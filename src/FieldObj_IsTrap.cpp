#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"

extern "C" const char *D_08A2964C;

int FieldObj_IsTrap(FieldObj *fieldObj)
{
    if (fieldObj) {
        const char *k = D_08A2964C;
        if (strncmp(fieldObj->name, k, strlen(k)) == 0)
            return 1;
    }
    return 0;
}
