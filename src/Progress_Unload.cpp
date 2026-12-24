#include "game/funcs.h"
#include "game/progress.h"
extern "C" char Progress_ReleasePack_method[];
extern "C" int ResTable_Remove(int);
extern "C" int Progress_SetState(void *, void *, int);

extern "C" int Progress_Unload(Progress *progress)
{
    Layout_Release((void *)(((char *)&progress->layout)));
    TexBank_Free(0x192);
    ResTable_Remove(0x443);
    LayoutRes_Unload(0x443);
    int result = Progress_SetState(((char *)&progress->state), (&Progress_ReleasePack_method), 0);
    return result;
}
