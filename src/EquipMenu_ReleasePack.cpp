#include "game/funcs.h"
#include "game/equip_menu.h"
extern "C" char EquipMenu_Finish_method[];
extern "C" int EquipMenu_ReleasePack(EquipMenu *p0){ int r0 = Task_SetState(((int)&p0->state), (&EquipMenu_Finish_method), 0); return r0; }
