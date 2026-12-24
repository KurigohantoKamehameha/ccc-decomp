#include "game/event_funcs.h"

struct S1 {
    char pad0[0x94];
    unsigned char eventActive;
};

extern "C" S1 g_ScriptContext;

unsigned char Event_IsActive(void)
{
    return g_ScriptContext.eventActive;
}
