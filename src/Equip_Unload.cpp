#include "game/funcs.h"
extern "C" char g_EquipText[];
extern "C" char EquipMenu_ReleasePack_method[];
extern "C" int MenuIndicator_Release(int);
extern "C" int FileRef_Free(void*);
extern "C" int ResTable_Remove(int);
extern "C" int Equip_Unload(int p0){ MenuIndicator_Release((p0 + 2176)); Layout_Release((void *)((p0 + 80))); FileRef_Free((&g_EquipText)); TexBank_Free(0x132); ResTable_Remove(0x413); LayoutRes_Unload(0x413); int r6 = Task_SetState((p0 + 2284), (&EquipMenu_ReleasePack_method), 0); return r6; }
