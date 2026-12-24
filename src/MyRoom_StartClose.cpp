#include "game/layout_funcs.h"
#include "game/my_room_funcs.h"

void MyRoom_StartClose(int p0)
{
    Layout_PlayMotion((Layout *)(p0 + 80), 0x5, 0x1, 0);
    MyRoom_SetPhase((MyRoom *)(p0 + 272), 0x2);
}
