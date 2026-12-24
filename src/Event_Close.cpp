#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/script_funcs.h"

extern "C" {
extern int g_Event;

void Event_Close(void)
{
    if (g_Event != 0) {
        FieldEffect_DeleteEventEffects();
        EventRes_ReleaseAll((EventRes *)(*(unsigned int *)(g_Event + 0x1c0)), 0);
        EventRes_ReleaseAllPaks((EventRes *)(char *)(*(unsigned int *)(g_Event + 0x1c0)));
        if (*(int *)(g_Event + 0x1c0) != 0) {
            EventRes_Dtor(*(int *)(g_Event + 0x1c0), 3);
            *(unsigned int *)(g_Event + 0x1c0) = 0;
        }
        Script_Release((Script *)(unsigned int *)(g_Event + 0xe0));
        Event_Dtor(g_Event, 3);
        g_Event = 0;
    }
    return;
}
}
