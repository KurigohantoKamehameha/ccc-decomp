#include "game/layout.h"
#include "game/reizyu.h"
extern "C" char ReizyuLeo_vtable[1];
extern "C" void Layout_Delete(void *, int);
extern "C" void Layout_Release(void *);
extern "C" void LayoutRes_Unload(int);
extern "C" void ResTable_Remove(int);
extern "C" void TexBank_Free(int);
extern "C" void Task_Dtor(void *, int);
extern "C" void Mem_Free(void *);

extern "C" void ReizyuLeo_Dtor(struct ReizyuLeo *leo, int f)
{
    if (leo) {
        leo->vtable = (void *)ReizyuLeo_vtable;
        Layout_Release(((char *)&leo->layout));
        TexBank_Free(0x146);
        ResTable_Remove(0x446);
        LayoutRes_Unload(0x447);
        Layout_Delete(((char *)&leo->layout), 2);
        Task_Dtor(leo, 0);
        if (f & 1)
            Mem_Free(leo);
    }
}
