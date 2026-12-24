#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/sg_dir.h"
#include "game/state_prop.h"

extern "C" MethodPtr SgDir_Unload_method;
extern "C" void SgDir_SetPhase(void *, int);
extern "C" void SgDir_SetState(void *, const MethodPtr *, bool);

extern "C" void SgDir_UpdateClose(struct SgDir *dir)
{
    switch (dir->state.phase) {
    case 0:
        Layout_PlayMotion(&dir->layout, 2, 1, 0);
        SgDir_SetPhase(((char *)&dir->state), 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&dir->layout))
            SgDir_SetState(((char *)&dir->state), &SgDir_Unload_method, false);
        break;
    }
}
