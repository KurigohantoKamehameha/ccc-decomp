#include "game/vec.h"

struct P { int a, b; };
extern "C" struct P g_MyRoomPos;
extern "C" struct Vec2 D_08A29590;
extern "C" float D_089BB8B0;
extern "C" void MyRoom_InitGlobal(void){ g_MyRoomPos.a = 0; g_MyRoomPos.b = 0; D_08A29590.x = D_089BB8B0; D_08A29590.y = D_089BB8B0; }
