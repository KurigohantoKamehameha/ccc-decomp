#include "game/vec.h"
#include "game/my_room_funcs.h"
#include "game/text_globals.h"
#include "game/my_room_globals.h"

extern "C" struct Vec2 D_08A29590;

void MyRoom_InitGlobal(void)
{
    g_MyRoomPos.data = 0;
    g_MyRoomPos.size = 0;
    D_08A29590.x = g_DefaultTextSize;
    D_08A29590.y = g_DefaultTextSize;
}
