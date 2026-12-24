#include "game/funcs.h"
#include "game/protos.h"
extern "C" int ObjectiveTimer_Update();

extern "C" void Field_UpdateObjectiveTimer(void)
{
    int r0 = Field_HasFlag(0x1);
    if (r0 == 0) {
        return;
    }
    ObjectiveTimer_Update();
    return;
}
