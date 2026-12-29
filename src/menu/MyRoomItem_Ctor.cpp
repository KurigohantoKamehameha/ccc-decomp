#include "game/my_room.h"
#include "game/my_room_item_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void *MyRoomItem_Ctor(void *memory)
{
    MyRoomItem *item = (MyRoomItem *)memory;
    item->name = 0;
    item->part = 0;
    item->part2 = 0;
    item->part3 = 0;
    item->textId = -1;
    item->helpTextId = -1;
    item->offsetY = 0.0f;
    item->costumeId = -1;
    return item;
}

#ifdef __cplusplus
}
#endif
