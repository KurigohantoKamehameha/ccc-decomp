#include "game/funcs.h"
#include "game/mode_select.h"
extern "C" int FileBuf_Release(void*);
extern "C" int MenuIndicator_Release(void*);
extern "C" int ResTable_Remove(int);
extern "C" int Mob_Delete(int);
extern "C" void ModeSelect_Unload(ModeSelect* p0){ FileBuf_Release(((char*)p0 + 176)); MenuIndicator_Release(((char*)p0 + 80)); LayoutRes_Unload(0x4B); TexBank_Free(0x105); ResTable_Remove(0x22); if (!((*(int *)&p0->f48) == 0)) { Mob_Delete((*(int *)&p0->f48)); } return; }
