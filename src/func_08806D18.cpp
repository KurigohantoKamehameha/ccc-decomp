#include "game/save.h"
#include "game/event_funcs.h"
#include "game/field_funcs.h"
#include "game/party_funcs.h"

extern "C" {
int func_08806D18(void)
{
    int r = 0;
    if (Event_IsActive())
        return 0;
    if (g_GameState.pauseMode)
        return 0;
    if (Field_HasFlag(0x400) || Field_HasFlag(0x40000))
        r = 1;
    if (Party_IsDown()) {
        Field_SetFlag(0x4000);
        r = 1;
    }
    return r;
}
}
