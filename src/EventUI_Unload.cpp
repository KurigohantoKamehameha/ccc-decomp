#include "game/funcs.h"
extern "C" char D_089B52D0[];
extern "C" int ResTable_Remove(int);
extern "C" int EventUI_SetState(int, void*, int);
extern "C" int EventUI_Unload(int p0){ Layout_Release((void *)((p0 + 80))); ResTable_Remove(0x438); LayoutRes_Unload(0x438); int r3 = EventUI_SetState((p0 + 176), (&D_089B52D0), 0); return r3; }
