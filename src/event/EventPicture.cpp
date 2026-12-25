#include "game/event_picture_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"

void *EventPicture_Ctor(void *arg0)
{
    (*(int *)((char *)arg0 + 0)) = -1;
    Surface_Ctor((Surface *)(void *)((signed char *)arg0 + 0x10));
    (*(int *)((char *)arg0 + 0x60)) = -1;
    (*(signed char *)((char *)arg0 + 0x64)) = 0;
    return arg0;
}

void EventPicture_Dtor(int arg0, int arg1)
{
    if (arg0 != 0) {
        Surface_Dtor((Surface *)(arg0 + 0x10), 2);
        if (arg1 & 1) {
            Mem_Free((void *)(arg0));
        }
    }
}
