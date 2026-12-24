#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"

extern "C" {
typedef int s32;
int Layout_HasFlags(Layout *, int);
extern s32 g_LayoutHidden;

void MyRoom_CheckMotionStop(s32 arg0)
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
