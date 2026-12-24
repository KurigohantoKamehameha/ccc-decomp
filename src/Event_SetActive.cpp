#include "game/event_funcs.h"

struct S1 {
    char pad0[0x94];
    unsigned char eventActive;
};

extern "C" S1 g_ScriptContext;

void Event_SetActive(int p0)
{
    g_ScriptContext.eventActive = (p0 & 0xFF);
}
