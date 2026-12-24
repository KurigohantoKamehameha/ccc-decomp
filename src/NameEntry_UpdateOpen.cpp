#include "game/screen_state.h"
#include "game/layout.h"
#include "game/name_entry.h"
#include "game/layout_funcs.h"
#include "game/name_entry_funcs.h"

extern "C" {
extern char s_select_base_add[1];
extern const ScreenStateFunc NameEntry_UpdateGender_method;

void NameEntry_UpdateOpen(NameEntry *nameEntry)
{
    switch (nameEntry->state.phase) {
    case 0:
        Layout_ShowPartNamed(&nameEntry->layout, s_select_base_add, 0);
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
