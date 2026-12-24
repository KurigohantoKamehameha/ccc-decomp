#include "game/field_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"

extern "C" char D_08A1FDF0[1];

void Field_RequestMapPak(void *t, int a)
{
    char buf[0x100];
    sprintf(buf, D_08A1FDF0, a);
    Pak_Request(buf, 0, -1, 0, 0);
}
