#include "game/funcs.h"
extern "C" int Equip_IsSlot0Locked(void){ int r0 = Flag_Get(0x3B); if (r0 == 0) { return 0; } return 0x1; }
