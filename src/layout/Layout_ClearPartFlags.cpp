#include "game/layout_funcs.h"

extern "C" {
extern unsigned int g_PartUseKeyOffsets, g_PartBlendOverride;

void Layout_ClearPartFlags(Layout *layout, int part, unsigned int flags)
{
    LayoutPart *layoutPart = Layout_GetPartInfo(layout, part);
    if (layoutPart) {
        layoutPart->flags &= ~flags;
        if (flags & g_PartUseKeyOffsets)
            Layout_GetPart(layout, part)->flags &= ~0x200;
        if (flags & g_PartBlendOverride) {
            MobPart *mobPart = Layout_GetPart(layout, part);
            mobPart->blend &= ~0x100;
        }
    }
}
}
