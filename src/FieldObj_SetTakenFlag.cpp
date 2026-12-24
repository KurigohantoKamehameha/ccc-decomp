#include "game/field_obj.h"
extern "C" {

typedef struct FieldObj FieldObj;

extern int Flag_SetObjTaken(int, int);

extern void FieldObj_SetTakenFlag(FieldObj *p0)
{
    int new_var;
    new_var = -1;
    if (p0->id == new_var) {
        return;
    }
    Flag_SetObjTaken(p0->id, new_var);
    return;
}
}
