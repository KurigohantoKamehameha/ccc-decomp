#include "game/field_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/field_globals.h"

extern "C" char D_08A1FBF0[1];

void Field_ReleaseLevelPak(void)
{
    char buf[0x100];
    memset(buf, 0, 0xFF);
    sprintf(buf, D_08A1FBF0, D_08B6CA30);
    Pak_ReleaseByName((int)buf);
    Pak_Release((int)(buf));
}
