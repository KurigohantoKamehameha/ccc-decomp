#include "game/event_picture_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void EventPicture_Dtor(int arg0, int arg1)
{
    if (arg0 != 0) {
        Surface_Dtor((Surface *)(arg0 + 0x10), 2);
        if (arg1 & 1) {
            Mem_Free((void *)(arg0));
        }
    }
}

#ifdef __cplusplus
}
#endif
