#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/my_room_funcs.h"
#include "game/layout_globals.h"

extern "C" {

void MyRoom_CheckMotionStop(int arg0)
{
    Layout *temp_s1;
    temp_s1 = (Layout *)(arg0 + 0xB0);
    if (Layout_HasFlags(temp_s1, g_LayoutHidden) != 0) {
        do {
            Layout_IsMotionStop((Layout *)(void *)(arg0 + 0x50));
        } while (0);
        return;
    }
    Layout_IsMotionStop(temp_s1);
}
}
