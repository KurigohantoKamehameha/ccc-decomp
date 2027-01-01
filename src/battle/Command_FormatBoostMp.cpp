#include "game/addr.h"
#include "game/item_param.h"
#include "game/command_funcs.h"

extern "C" {
#ifdef CCC_PORT
int sprintf(char *, const char *, ...);
void *memset(void *, int, UAddr);
extern char D_08A2E2A0[];
#define BUFFER D_08A2E2A0
#else
int sprintf(...);
int memset(...);
#define BUFFER 0x8a2e2a0
#endif

UAddr Command_FormatBoostMp(EquipParam *equip)
{
    unsigned int maxMp;

    if (!equip) {
        return 0;
    }
    maxMp = equip->maxMp;
    memset(BUFFER, 0, 0x100);
    sprintf(BUFFER, "boost_mp(%02d);", maxMp);
    {
        Addr ret_v = (Addr)BUFFER;
        return ret_v;
    }
}
}
