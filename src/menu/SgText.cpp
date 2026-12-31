#include "game/addr.h"
#include "game/libc_funcs.h"
#include "game/sg_text_funcs.h"

void *SgText_Ctor(void *text, int unused0, int unused1, int unused2)
{
    SgText_Clear((Addr)text, unused0, unused1, unused2);
    return text;
}

void SgText_Clear(Addr text, int unused, int unused2, int unused3)
{
    memset((void *)text, 0, 0x30);
    memset((void *)(text + 48), 0, 0x7D0);
}
