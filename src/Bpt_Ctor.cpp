#include "game/bpt.h"
#include "game/bpt_funcs.h"
#include "game/task_funcs.h"
#include "game/bpt_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *Bpt_Ctor(Bpt *bpt)
{
    Task_Ctor((Task *)bpt, 0);
    bpt->vtable = &Bpt_vtable;
    return bpt;
}

#ifdef __cplusplus
}
#endif
