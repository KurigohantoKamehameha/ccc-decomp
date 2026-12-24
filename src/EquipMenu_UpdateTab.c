#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
struct O { char p[0x50]; Layout f50; char padB0[0xA40]; int fAF0; };
extern int g_EquipMenuEqpHelp02Part;
void EquipMenu_UpdateTab(struct O *o){ if (o->fAF0 == 0) Layout_SetPartNamed(&o->f50, g_EquipMenuEqpHelp02Part, 0x1320008); else if (o->fAF0 == 1) Layout_SetPartNamed(&o->f50, g_EquipMenuEqpHelp02Part, 0x1320009); }
