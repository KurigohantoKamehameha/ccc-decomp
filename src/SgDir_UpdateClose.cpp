#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/sg_dir.h"
struct PMF { short d; short i; void *f; };

extern "C" struct PMF SgDir_Unload_method;
extern "C" void SgDir_SetPhase(void *, int);
extern "C" void SgDir_SetState(void *, const struct PMF *, bool);
extern "C" void SgDir_UpdateClose(struct SgDir *dir)
{
    switch (dir->state.phase) {
    case 0:
        Layout_PlayMotion(&dir->layout, 2, 1, 0);
        SgDir_SetPhase(((char *)&dir->state), 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&dir->layout)) SgDir_SetState(((char *)&dir->state), &SgDir_Unload_method, false);
        break;
    }
}
