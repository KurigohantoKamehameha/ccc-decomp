#include "game/funcs.h"
#include "game/equip_menu.h"
extern "C" char g_EquipText[];
extern "C" char EquipMenu_ReleasePack_method[];
extern "C" int MenuIndicator_Release(int);
extern "C" int FileRef_Free(void *);
extern "C" int ResTable_Remove(int);

extern "C" int Equip_Unload(EquipMenu *menu)
{
    MenuIndicator_Release(((int)&menu->indicator));
    Layout_Release((void *)(((int)&menu->layout)));
    FileRef_Free((&g_EquipText));
    TexBank_Free(0x132);
    ResTable_Remove(0x413);
    LayoutRes_Unload(0x413);
    int result = Task_SetState(((int)&menu->state), (&EquipMenu_ReleasePack_method), 0);
    return result;
}
