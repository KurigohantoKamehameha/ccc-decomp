#include "game/funcs.h"
#include "game/equip_menu.h"
extern "C" char g_EquipText[];
extern "C" char EquipMenu_ReleasePack_method[];
extern "C" int MenuIndicator_Release(int);
extern "C" int FileRef_Free(void*);
extern "C" int ResTable_Remove(int);
extern "C" int Equip_Unload(EquipMenu *p0){ MenuIndicator_Release(((int)&p0->indicator)); Layout_Release((void *)(((int)&p0->layout))); FileRef_Free((&g_EquipText)); TexBank_Free(0x132); ResTable_Remove(0x413); LayoutRes_Unload(0x413); int r6 = Task_SetState(((int)&p0->state), (&EquipMenu_ReleasePack_method), 0); return r6; }
