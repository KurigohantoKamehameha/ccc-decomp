#include "game/layout.h"
#include "game/area_title.h"
extern "C" char AreaTitle_vtable[1];
extern "C" void Layout_Delete(void *, int);
extern "C" void Layout_Release(void *);
extern "C" void LayoutRes_Unload(int);
extern "C" void ResTable_Remove(int);
extern "C" void TexBank_Free(int);
extern "C" void Task_Dtor(void *, int);
extern "C" void Mem_Free(void *);

extern "C" void AreaTitle_Dtor(AreaTitle *areaTitle, int f)
{
    if (areaTitle) {
        areaTitle->vtable = (void *)AreaTitle_vtable;
        Layout_Release(((char *)areaTitle + 0x50));
        TexBank_Free(0x115);
        ResTable_Remove(0x15);
        LayoutRes_Unload(0x3C);
        Layout_Delete(((char *)areaTitle + 0x50), 2);
        Task_Dtor(areaTitle, 0);
        if (f & 1)
            Mem_Free(areaTitle);
    }
}
