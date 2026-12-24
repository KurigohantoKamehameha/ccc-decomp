#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"

extern "C" {
extern int Event_IsActive(void);
extern int Party_IsDown(void);
extern void Field_SetFlag(unsigned int);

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
