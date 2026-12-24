#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/flag_funcs.h"
extern "C" {
typedef struct FieldObj FieldObj;

extern void FieldObj_SetTakenFlag(FieldObj *fieldObj)
{
    int new_var;
    new_var = -1;
    if (fieldObj->id == new_var) {
        return;
    }
    Flag_SetObjTaken(fieldObj->id, new_var);
    return;
}
}
