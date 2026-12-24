#include "game/shadow.h"
#include "game/camera_funcs.h"
#include "game/edram_funcs.h"
#include "game/mem_funcs.h"
#include "game/shadow_funcs.h"

extern "C" {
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
