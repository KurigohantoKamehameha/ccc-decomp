#include "game/field_obj.h"
extern "C" {

typedef struct FieldObj FieldObj;

extern int Flag_SetObjTaken(int, int);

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
