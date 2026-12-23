#include "game/funcs.h"
extern "C" int Equip_IsSlot1Locked(void){ int r0 = Flag_Get(0x3C); if (r0 == 0) { return 0; } return 0x1; }
