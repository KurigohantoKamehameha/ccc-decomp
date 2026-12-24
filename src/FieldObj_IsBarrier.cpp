#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"
#include "game/field_obj_globals.h"

extern "C" char D_089BDB98[];

void FieldObj_IsBarrier(FieldObj *fieldObj)
{
    if (!(fieldObj->name[0] == 0)) {
        int r0 = (int)strstr((const char *)(&D_089BDAD0), ((char *)fieldObj + 288));
        if (!(r0 != 0)) {
            int r1 = (int)strstr((const char *)(&D_089BDB98), ((char *)fieldObj + 288));
            if (!(r1 != 0)) {
                fieldObj->drawFlags = (fieldObj->drawFlags | 0x4);
            }
        }
    }
    return;
}
