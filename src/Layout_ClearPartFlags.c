#include "game/layout_funcs.h"

extern unsigned int D_08A29364, D_08A29368;
void Layout_ClearPartFlags(Layout *l, int part, unsigned int flags)
{ LayoutPart *p = Layout_GetPartInfo(l, part);
 if (p) { p->flags &= ~flags;
 if (flags & D_08A29364) Layout_GetPart(l, part)->flags &= ~0x200;
 if (flags & D_08A29368) { MobPart *b = Layout_GetPart(l, part); b->f8 &= ~0x100; } } }
