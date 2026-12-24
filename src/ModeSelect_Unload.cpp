#include "game/funcs.h"
#include "game/mode_select.h"
extern "C" int FileBuf_Release(void *);
extern "C" int MenuIndicator_Release(void *);
extern "C" int ResTable_Remove(int);
extern "C" int Mob_Delete(int);

extern "C" void ModeSelect_Unload(ModeSelect *select)
{
    FileBuf_Release(((char *)&select->text));
    MenuIndicator_Release(((char *)&select->indicator));
    LayoutRes_Unload(0x4B);
    TexBank_Free(0x105);
    ResTable_Remove(0x22);
    if (!((*(int *)&select->mob) == 0)) {
        Mob_Delete((*(int *)&select->mob));
    }
}
