#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
struct O { char p[0x50]; Layout f50; char padB0[0x7C4]; int f874; unsigned char f878; char q[0xB]; unsigned char f884; char r[3]; int f888; unsigned char f88C; };
extern int D_089B8808[1], D_089B8818[1]; extern char D_089B8824[1], D_089B8830[1], D_089B883C[1], D_089B8848[1], D_089B8854[1];
void OptionMenu_SetStageParts(struct O *o){ Layout_SetPartNamed(&o->f50, D_089B8824, D_089B8808[o->f874]); Layout_SetPartNamed(&o->f50, D_089B8830, o->f878 ? 0x13B0012 : 0x13B0013); Layout_SetPartNamed(&o->f50, D_089B883C, o->f884 ? 0x13B0014 : 0x13B0015); Layout_SetPartNamed(&o->f50, D_089B8848, D_089B8818[o->f888]); Layout_SetPartNamed(&o->f50, D_089B8854, o->f88C ? 0x13B0012 : 0x13B0013); }
