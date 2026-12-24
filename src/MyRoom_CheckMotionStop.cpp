#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"

extern "C" {

int Layout_HasFlags(Layout *, int);
extern int g_LayoutHidden;

void MyRoom_CheckMotionStop(int arg0)
{
    Layout *temp_s1;
    temp_s1 = (Layout *)(arg0 + 0xB0);
    if (Layout_HasFlags(temp_s1, g_LayoutHidden) != 0) {
        do {
            Layout_IsMotionStop((void *)(arg0 + 0x50));
        } while (0);
        return;
    }
    Layout_IsMotionStop(temp_s1);
}
}
