#include "game/tex_ref.h"
#include "game/tex_bank.h"

extern "C" TexBankEntry *TexBank_Get(int id);

extern "C" TexRef *TexBank_GetImage(int h)
{
    int id = h >> 16;
    int i;
    TexBankEntry *e;
    if (id == -1 || id < 0 || id >= 0x400)
        return 0;
    i = h & 0xFFFF;
    e = TexBank_Get(id);
    if (!e)
        return 0;
    if (i >= e->count && id != 0 && id != 1)
        return 0;
    if (id != 0 && id != 1 && ((int)((TexRef *)e->textures)[i].texture) == 0)
        return 0;
    return &((TexRef *)e->textures)[i];
}
