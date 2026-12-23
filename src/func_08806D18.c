#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"

extern int Event_IsActive(void);
extern int func_08821E98(void);
extern void Field_SetFlag(unsigned int);
int func_08806D18(void)
{
    int r = 0;
    if (Event_IsActive()) return 0;
    if (g_GameState.f0) return 0;
    if (Field_HasFlag(0x400) || Field_HasFlag(0x40000)) r = 1;
    if (func_08821E98()) {
        Field_SetFlag(0x4000);
        r = 1;
    }
    return r;
}
