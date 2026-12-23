#include "game/funcs.h"
#include "game/asset_selection.h"

extern "C" {
struct AssetPaths {
    char first[128];
    char second[128];
    unsigned int id;
    int state;
};

void Pak_ReleaseByName(AssetPaths *);
void SgPack_Release(void);
AssetSelection SgList_GetCurrent(void);
const char *MainMenu_MakeSgPakName(AssetSelection *);
const char *MainMenu_MakeSgTxbPath(AssetSelection *);
int SgEntry_GetTexBank(AssetSelection *);
void SgEntry_Dtor(AssetSelection *, int);
unsigned int strlen(const char *);
void *memcpy(void *, const void *, unsigned int);

int SgPack_StartLoad(AssetPaths *paths)
{
    if (paths->state == 2) {
        Pak_ReleaseByName(paths);
        Pak_Release((int)(paths->first));
    }
    SgPack_Release();
    AssetSelection selection;
    selection = SgList_GetCurrent();
    if (!selection.valid) {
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
    memcpy(paths->first, first, firstLength);
    memcpy(paths->second, second, secondLength);
    paths->id = (unsigned int)id << 16;
    int ready = 1;
    paths->state = ready;
    SgEntry_Dtor(&selection, 2);
    return 1;
}
}
