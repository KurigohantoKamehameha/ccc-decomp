#include "game/screen_state.h"
#include "game/osioki.h"
#include "game/osioki_funcs.h"
#include "game/obj_file_funcs.h"

extern const ScreenStateFunc Osioki_Finish_method;
extern char s_pack_osioki_pak[1];

void Osioki_ReleasePack(Osioki *osioki)
{
    unsigned int uVar1;
    int iVar2;

    Pak_Release(s_pack_osioki_pak);
    uVar1 = Osioki_MakePakPath(osioki, osioki->charaId, 1);
    iVar2 = ObjFile_FindEntry(uVar1);
    if (iVar2 != 0) {
        Pak_Release(uVar1);
    }
    Osioki_SetState((char *)&osioki->state, Osioki_Finish_method, 0);
    return;
}
