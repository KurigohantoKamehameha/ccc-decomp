#include "game/screen_state.h"
#include "game/my_room.h"
#include "game/my_room_funcs.h"

extern "C" const ScreenStateFunc D_089BCDB8;

void MyRoom_StartOpen(MyRoom *myRoom)
{
    if (!(myRoom->step != 0)) {
        MyRoom_SetState((ScreenState *)((char *)myRoom + 272), D_089BCDB8, 0);
    }
    return;
}
