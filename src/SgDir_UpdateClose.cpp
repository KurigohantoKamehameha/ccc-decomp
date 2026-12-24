#include "game/screen_state.h"
#include "game/layout.h"
#include "game/sg_dir.h"
#include "game/state_prop.h"
#include "game/layout_funcs.h"
#include "game/sg_dir_funcs.h"

extern "C" const ScreenStateFunc SgDir_Unload_method;

void SgDir_UpdateClose(SgDir *dir)
{
    switch (dir->state.phase) {
    case 0:
        Layout_PlayMotion(&dir->layout, 2, 1, 0);
        SgDir_SetPhase(&dir->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&dir->layout))
            SgDir_SetState(&dir->state, SgDir_Unload_method, false);
        break;
    }
}
