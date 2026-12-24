#include "game/my_room.h"
#include "game/my_room_funcs.h"

extern "C" char D_089BCDB8[];
extern "C" int MyRoom_SetState(void *, void *, int);

void MyRoom_StartOpen(MyRoom *myRoom)
{
    if (!(myRoom->step != 0)) {
        MyRoom_SetState(((char *)myRoom + 272), (&D_089BCDB8), 0);
    }
    return;
}
