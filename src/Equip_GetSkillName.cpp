#include "game/funcs.h"
#include "game/equip_menu.h"
extern "C" int Equip_GetSkillName(EquipMenu* p0){ if (p0 == 0) { return 0; } int r0 = ChaData_Text0(p0->f28); return r0; }
