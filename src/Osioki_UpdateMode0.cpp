#include "game/osioki_screen.h"
#include "game/layout.h"

extern "C" {
extern int Layout_IsMotionStop(Layout *);
extern void Osioki_SetParam(OsiokiProperty *property, const OsiokiValue *value);

void Osioki_UpdateMode0(OsiokiScreen *screen)
{
    if (*(int *)((char *)screen + 0x340) == 0) {
        struct {
            OsiokiValue next;
            OsiokiScreen *owner;
        } local;

        OsiokiScreen *owner;
        local.owner = screen;
        int ready = Layout_IsMotionStop((Layout *)((char *)screen + 0x50));
        owner = local.owner;
        if (ready) {
            local.owner = owner;
            ready = Layout_IsMotionStop((Layout *)((char *)owner + 0x230));
            owner = local.owner;
            if (ready) {
                int second = owner->property.current.fields.second;
                local.next.fields.first = owner->property.current.fields.first;
                unsigned char kind = owner->property.current.kind;
                local.next.fields.second = second;
                local.next.kind = kind;
                local.next.enabled = 1;
                Osioki_SetParam(&owner->property, &local.next);
            }
        }
    }
}
}
