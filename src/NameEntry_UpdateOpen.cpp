#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/name_entry.h"

extern "C" {
extern char s_select_base_add[1], NameEntry_UpdateGender_method[1];
void NameEntry_SetPhase(void *, int);
void NameEntry_SetState(void *, void *, int);

void NameEntry_UpdateOpen(NameEntry *nameEntry)
{
    switch (nameEntry->state.phase) {
    case 0:
        Layout_ShowPartNamed(&nameEntry->layout, (int)s_select_base_add, 0);
        Layout_PlayMotion(&nameEntry->layout, 0, 0, 0);
        NameEntry_SetPhase(&nameEntry->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&nameEntry->layout) == 1)
            NameEntry_SetState(&nameEntry->state, NameEntry_UpdateGender_method, 0);
        break;
    }
}
}
