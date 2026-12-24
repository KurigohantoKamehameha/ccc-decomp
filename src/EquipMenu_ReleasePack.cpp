#include "game/funcs.h"
extern "C" char EquipMenu_Finish_method[];
extern "C" int EquipMenu_ReleasePack(int p0){ int r0 = Task_SetState((p0 + 2284), (&EquipMenu_Finish_method), 0); return r0; }
