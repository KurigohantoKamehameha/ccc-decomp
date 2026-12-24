#include "game/funcs.h"
#include "game/protos.h"
#include "game/shadow.h"

extern "C" {
extern void Edram_Delete(void *);
extern void Camera_Dtor(void *, int);

void Shadow_Delete(Shadow *o)
{
    if (o->texture) {
        if (o->flags & 2)
            Edram_Delete(o->texture);
        else
            Mem_FreeHeap3(o->texture);
    }
    if (o->copyList)
        Mem_FreeHeap3(o->copyList);
    if (o) {
        Camera_Dtor(((char *)&o->camera), 2);
        Mem_Free(o);
    }
}
}
