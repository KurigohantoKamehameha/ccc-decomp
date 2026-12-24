#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/script_funcs.h"
#include "game/event_globals.h"

extern "C" {

void Event_Close(void)
{
    if ((*(int *)&g_Event) != 0) {
        FieldEffect_DeleteEventEffects();
        EventRes_ReleaseAll((EventRes *)(*(unsigned int *)((*(int *)&g_Event) + 0x1c0)), 0);
        EventRes_ReleaseAllPaks((EventRes *)(char *)(*(unsigned int *)((*(int *)&g_Event) + 0x1c0)));
        if (*(int *)((*(int *)&g_Event) + 0x1c0) != 0) {
            EventRes_Dtor(*(int *)((*(int *)&g_Event) + 0x1c0), 3);
            *(unsigned int *)((*(int *)&g_Event) + 0x1c0) = 0;
        }
        Script_Release((Script *)(unsigned int *)((*(int *)&g_Event) + 0xe0));
        Event_Dtor((*(int *)&g_Event), 3);
        (*(int *)&g_Event) = 0;
    }
    return;
}
}
