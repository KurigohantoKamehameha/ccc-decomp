#include "game/funcs.h"
#include "game/asset_selection.h"
#include "game/sg_pack.h"
extern "C" {


void Pak_ReleaseByName(SgPack *);
void SgPack_Release(void);
AssetSelection SgList_GetCurrent(void);
const char *MainMenu_MakeSgPakName(AssetSelection *);
const char *MainMenu_MakeSgTxbPath(AssetSelection *);
int SgEntry_GetTexBank(AssetSelection *);
void SgEntry_Dtor(AssetSelection *, int);
unsigned int strlen(const char *);
void *memcpy(void *, const void *, unsigned int);

int SgPack_StartLoad(SgPack *paths)
{
    if (paths->state == 2) {
        Pak_ReleaseByName(paths);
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
