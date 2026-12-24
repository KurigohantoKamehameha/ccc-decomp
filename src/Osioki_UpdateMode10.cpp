#include "game/osioki_screen.h"
#include "game/layout.h"

extern "C" {
extern int Layout_IsMotionStop(Layout *);

extern void Osioki_SetParam(OsiokiProperty *property, const OsiokiValue *value);

void Osioki_UpdateMode10(OsiokiScreen *screen)
{
    struct {
        OsiokiValue next;
        OsiokiScreen *owner;
    } local;

    local.owner = screen;
    int ready = Layout_IsMotionStop(&screen->layout1D0);
    OsiokiScreen *owner = local.owner;
    if (ready) {
        int second = owner->property.current.fields.second;
        int first = owner->property.current.fields.first;
        local.next.fields.first = first;
        unsigned char kind = owner->property.current.kind;
        local.next.fields.second = second;
        local.next.kind = kind;
        local.next.enabled = 1;
        Osioki_SetParam(&owner->property, &local.next);
    }
}
}
