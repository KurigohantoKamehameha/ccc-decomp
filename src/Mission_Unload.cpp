#include "game/funcs.h"
#include "game/mission.h"
extern "C" char Mission_Finish_method[];
extern "C" int ResTable_Remove(int);
extern "C" int Mission_SetState(void *, void*, int);
extern "C" int Mission_Unload(Mission *p0){ Layout_Release((void *)(((char *)&p0->layout))); TexBank_Free(0x272); ResTable_Remove(0x43E); LayoutRes_Unload(0x43E); int r4 = Mission_SetState(((char *)&p0->state), (&Mission_Finish_method), 0); return r4; }
