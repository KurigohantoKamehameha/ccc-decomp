#include "game/funcs.h"
#include "game/bpt.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int Bpt_vtable;

void *Bpt_Ctor(Bpt *bpt)
{
    List_Init(bpt, 0);
    bpt->vtable = &Bpt_vtable;
    return bpt;
}

#ifdef __cplusplus
}
#endif
