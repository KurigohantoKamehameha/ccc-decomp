#include "game/funcs.h"
#include "game/mission.h"
extern "C" char Mission_Finish_method[];
extern "C" int ResTable_Remove(int);
extern "C" int Mission_SetState(void *, void *, int);

extern "C" int Mission_Unload(Mission *mission)
{
    Layout_Release((void *)(((char *)&mission->layout)));
    TexBank_Free(0x272);
    ResTable_Remove(0x43E);
    LayoutRes_Unload(0x43E);
    int result = Mission_SetState(((char *)&mission->state), (&Mission_Finish_method), 0);
    return result;
}
