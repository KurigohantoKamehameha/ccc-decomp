#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/name_entry.h"

extern "C" {
extern char s_select_base_add[1], NameEntry_UpdateGender_method[1];
void NameEntry_SetPhase(void *, int);
void NameEntry_SetState(void *, void *, int);

void NameEntry_UpdateOpen(NameEntry *o)
{
    switch (o->state.phase) {
    case 0:
        Layout_ShowPartNamed(&o->layout, (int)s_select_base_add, 0);
        Layout_PlayMotion(&o->layout, 0, 0, 0);
        NameEntry_SetPhase(&o->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&o->layout) == 1)
            NameEntry_SetState(&o->state, NameEntry_UpdateGender_method, 0);
        break;
    }
}
}
