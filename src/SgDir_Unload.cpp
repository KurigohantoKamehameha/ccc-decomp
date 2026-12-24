#include "game/funcs.h"
#include "game/sg_dir.h"
extern "C" int g_Sound;
extern "C" char SgDir_Finish_method[];
extern "C" int ResTable_Remove(int);
extern "C" int SgDir_SetState(void *, void *, int);

extern "C" int SgDir_Unload(SgDir *dir)
{
    Layout_Release((void *)(((char *)&dir->layout)));
    Sound_FreeBank(g_Sound, 0xD);
    TexBank_Free(0x266);
    ResTable_Remove(0x428);
    LayoutRes_Unload(0x428);
    int result = SgDir_SetState(((char *)&dir->state), (&SgDir_Finish_method), 0);
    return result;
}
