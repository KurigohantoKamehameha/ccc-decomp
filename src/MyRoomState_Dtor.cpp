#include "game/mem_funcs.h"
#include "game/my_room_state_funcs.h"

void MyRoomState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
