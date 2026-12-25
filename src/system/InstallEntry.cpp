#include "game/install_entry_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

void *InstallEntry_Ctor(void *param_1, char *param_2, unsigned char param_3)
{
    unsigned int sVar1;

    memset(param_1, 0, 0x10);
    if (param_2 != (char *)0x0) {
        sVar1 = strlen(param_2);
        if ((int)sVar1 > 0xc) {
            return param_1;
        }
        memcpy(param_1, param_2, 0xc);
    }
    *(unsigned char *)((int)param_1 + 0xd) = param_3 != '\0';
    return param_1;
}

void InstallEntry_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
