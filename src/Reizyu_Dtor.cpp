#include "game/funcs.h"
#include "game/reizyu.h"
extern "C" char Reizyu_vtable[1];
extern "C" void ResTable_Remove(int);

extern "C" void Reizyu_Dtor(struct Reizyu *reizyu, int f)
{
    if (reizyu) {
        reizyu->vtable = Reizyu_vtable;
        Layout_Release(((char *)&reizyu->layout));
        TexBank_Free(0x13C);
        ResTable_Remove(0x417);
        LayoutRes_Unload(0x417);
        Layout_Delete((int)(((char *)&reizyu->layout)), 2);
        Task_Dtor(reizyu, 0);
        if (f & 1)
            Mem_Free(reizyu);
    }
}
