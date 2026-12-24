#include "game/my_room_item_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void *MyRoomItem_Ctor(void *arg0)
{
    (*(int *)((char *)arg0 + 0)) = 0;
    (*(int *)((char *)arg0 + 4)) = 0;
    (*(int *)((char *)arg0 + 8)) = 0;
    (*(int *)((char *)arg0 + 0xC)) = 0;
    (*(int *)((char *)arg0 + 0x10)) = -1;
    (*(int *)((char *)arg0 + 0x14)) = -1;
    (*(float *)((char *)arg0 + 0x18)) = 0.0f;
    (*(int *)((char *)arg0 + 0x1C)) = -1;
    return arg0;
}

#ifdef __cplusplus
}
#endif
