#include "game/funcs.h"
#include "game/bpt.h"
#include "game/bpt_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int Bpt_vtable;

void *Bpt_Ctor(Bpt *bpt)
{
    Task_Ctor(bpt, 0);
    bpt->vtable = &Bpt_vtable;
    return bpt;
}

#ifdef __cplusplus
}
#endif
