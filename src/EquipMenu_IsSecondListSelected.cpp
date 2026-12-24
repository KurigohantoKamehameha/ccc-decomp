#include "game/equip_menu.h"

extern "C" int EquipMenu_IsSecondListSelected(EquipMenu* p0){ if ((p0->state.phase < 9) != 0) { return 0; } if ((p0->state.phase < 14) == 0) { return 0; } return 0x1; }
