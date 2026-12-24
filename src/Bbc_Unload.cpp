#include "game/funcs.h"
#include "game/advice.h"
extern "C" char Advice_ReleasePack_method[];
extern "C" int ResTable_Remove(int);
extern "C" int Advice_SetState(void *, void *, int);

extern "C" int Bbc_Unload(Advice *advice)
{
    Layout_Release((void *)(((char *)&advice->layout)));
    TexBank_Free(0x194);
    ResTable_Remove(0x444);
    LayoutRes_Unload(0x444);
    int result = Advice_SetState(((char *)&advice->state), (&Advice_ReleasePack_method), 0);
    return result;
}
