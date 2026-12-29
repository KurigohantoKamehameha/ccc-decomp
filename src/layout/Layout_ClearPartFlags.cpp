#include "game/layout_funcs.h"

extern "C" {
extern unsigned int D_08A29364, D_08A29368;

void Layout_ClearPartFlags(Layout *layout, int part, unsigned int flags)
{
    LayoutPart *layoutPart = Layout_GetPartInfo(layout, part);
    if (layoutPart) {
        layoutPart->flags &= ~flags;
        if (flags & D_08A29364)
            Layout_GetPart(layout, part)->flags &= ~0x200;
        if (flags & D_08A29368) {
            MobPart *b = Layout_GetPart(layout, part);
            b->blend &= ~0x100;
        }
    }
}
}
