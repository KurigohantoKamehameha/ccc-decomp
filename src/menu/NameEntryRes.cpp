#include "game/ref.h"
#include "game/mem_funcs.h"
#include "game/name_entry_res_funcs.h"

void *NameEntryRes_Ctor(void *p)
{
    NameEntryRes_Clear(p);
    return p;
}

struct H {
    int flags;
    REF(void) self;

    H(void *s, int f)
    {
        self = s;
        flags = f;
    }
};

void NameEntryRes_Dtor(void *self, int flags)
{
    int deleteFlags = flags;
    void *memory = self;
    if (memory) {
        H held(memory, deleteFlags);
        NameEntryRes_Release(memory);
        memory = held.self;
        deleteFlags = held.flags;
        if (deleteFlags & 1)
            Mem_Free(memory);
    }
}

struct S1 {
    int f0;
    int f4;
    int f8;
};

void NameEntryRes_Clear(void *resArg)
{
    S1 *res = (S1 *)resArg;
    res->f0 = 0;
    res->f4 = 0;
    res->f8 = 0;
}

void NameEntryRes_Release(void *unused)
{
}
