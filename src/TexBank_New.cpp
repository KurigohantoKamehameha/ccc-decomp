#include "game/tex_bank.h"

extern "C" char TexRef_Ctor[];
extern "C" TexBankEntry *TexBank_FindFree(void *);
extern "C" int __vec_new(int, int, int, void *);
extern "C" int TexBank_SetSlot(int, int);

extern "C" void *TexBank_New(int p0, int p1)
{
    int l0;
    TexBankEntry *r0 = TexBank_FindFree((&l0));
    if (r0 == 0) {
        return 0;
    }
    int r1 = __vec_new(0, p1, 0x18, (&TexRef_Ctor));
    r0->textures = (void *)(r1);
    r0->id = p0;
    r0->count = p1;
    r0->file = (void *)(0);
    TexBank_SetSlot(p0, l0);
    return r0;
}
