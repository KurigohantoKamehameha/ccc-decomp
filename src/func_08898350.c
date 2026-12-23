#include "game/osioki_screen.h"
extern int Layout_IsMotionStop(void *);

extern void func_089A2B90(OsiokiProperty *property, const OsiokiValue *value);

void func_08898350(OsiokiScreen *screen)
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
        func_089A2B90(&owner->property, &local.next);
    }
}
