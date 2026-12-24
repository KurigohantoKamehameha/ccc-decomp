#include "game/load_wait_funcs.h"
#include "game/game_flow_funcs.h"

extern "C" int Pak_PendingCount();

void LoadWait_Update(void)
{
    int r0 = Pak_PendingCount();
    if (r0 != 0) {
        return;
    }
    int r1 = (int)GameFlow_Get();
    GameFlow_CloseLoadState((GameFlow *)r1);
    return;
}
