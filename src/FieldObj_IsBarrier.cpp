#include "game/field_obj.h"

extern "C" char D_089BDAD0[];
extern "C" char D_089BDB98[];
extern "C" int strstr(void *, void *);

extern "C" void FieldObj_IsBarrier(FieldObj *fieldObj)
{
    if (!(fieldObj->name[0] == 0)) {
        int r0 = strstr((&D_089BDAD0), ((char *)fieldObj + 288));
        if (!(r0 != 0)) {
            int r1 = strstr((&D_089BDB98), ((char *)fieldObj + 288));
            if (!(r1 != 0)) {
                fieldObj->drawFlags = (fieldObj->drawFlags | 0x4);
            }
        }
    }
    return;
}
