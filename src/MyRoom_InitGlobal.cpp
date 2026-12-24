#include "game/vec.h"
#include "game/my_room_funcs.h"

struct P {
    int a, b;
};
extern "C" struct P g_MyRoomPos;
extern "C" struct Vec2 D_08A29590;
extern "C" float g_DefaultTextSize;

void MyRoom_InitGlobal(void)
{
    g_MyRoomPos.a = 0;
    g_MyRoomPos.b = 0;
    D_08A29590.x = g_DefaultTextSize;
    D_08A29590.y = g_DefaultTextSize;
}
