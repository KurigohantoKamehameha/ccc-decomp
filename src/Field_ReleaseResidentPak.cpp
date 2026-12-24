#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
extern char D_08A20250[1];
extern char D_08A2026C[1];

void Field_ReleaseResidentPak(void)
{
    int iVar1;
    unsigned char auStack_110[256];

    iVar1 = BgField_Get();
    if (iVar1 != 0) {
        if (*(int *)(iVar1 + 0x1ac) == 1) {
            sprintf((char *)auStack_110, D_08A20250);
        } else {
            sprintf((char *)auStack_110, D_08A2026C);
        }
        Pak_ReleaseByName((int)auStack_110);
        Pak_Release((int)auStack_110);
    }
    return;
}
}
