#include "game/asset_selection.h"
#include "game/sg_pack.h"
#include "game/libc_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/pak_funcs.h"
#include "game/sg_entry_funcs.h"
#include "game/sg_pack_funcs.h"
extern "C" {
AssetSelection SgList_GetCurrent(void);

int SgPack_StartLoad(SgPack *paths)
{
    if (paths->state == 2) {
        Pak_ReleaseByName((int)paths);
        Pak_Release((int)(paths->packPath));
    }
    SgPack_Release();
    AssetSelection selection;
    selection = SgList_GetCurrent();
    if (!selection.unlocked) {
        SgEntry_Dtor(&selection, 2);
        return 0;
    }
    const char *first = MainMenu_MakeSgPakName(&selection);
    const char *second = MainMenu_MakeSgTxbPath(&selection);
    int id = SgEntry_GetTexBank(&selection);
    if (!first || !second || id == -1) {
        SgEntry_Dtor(&selection, 2);
        return 0;
    }
    unsigned int firstLength = strlen(first);
    unsigned int secondLength = strlen(second);
    if (firstLength >= 128 || secondLength >= 128) {
        SgEntry_Dtor(&selection, 2);
        return 0;
    }
    memcpy(paths->packPath, first, firstLength);
    memcpy(paths->texturePath, second, secondLength);
    paths->imageId = (unsigned int)id << 16;
    int ready = 1;
    paths->state = ready;
    SgEntry_Dtor(&selection, 2);
    return 1;
}
}
