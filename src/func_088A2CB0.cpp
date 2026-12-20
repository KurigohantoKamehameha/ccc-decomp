#include "game/asset_selection.h"

extern "C" {
struct AssetPaths {
    char first[128];
    char second[128];
    unsigned int id;
    int state;
};

void Pak_ReleaseByName(AssetPaths *);
void Pak_Release(const char *);
void func_088A2AB4(void);
AssetSelection func_088A3E14(void);
const char *MainMenu_MakeSgPakName(AssetSelection *);
const char *MainMenu_MakeSgTxbPath(AssetSelection *);
int func_088A42FC(AssetSelection *);
void func_088A3D44(AssetSelection *, int);
unsigned int strlen(const char *);
void *memcpy(void *, const void *, unsigned int);

int func_088A2CB0(AssetPaths *paths)
{
    if (paths->state == 2) {
        Pak_ReleaseByName(paths);
        Pak_Release(paths->first);
    }
    func_088A2AB4();
    AssetSelection selection;
    selection = func_088A3E14();
    if (!selection.valid) {
        func_088A3D44(&selection, 2);
        return 0;
    }
    const char *first = MainMenu_MakeSgPakName(&selection);
    const char *second = MainMenu_MakeSgTxbPath(&selection);
    int id = func_088A42FC(&selection);
    if (!first || !second || id == -1) {
        func_088A3D44(&selection, 2);
        return 0;
    }
    unsigned int firstLength = strlen(first);
    unsigned int secondLength = strlen(second);
    if (firstLength >= 128 || secondLength >= 128) {
        func_088A3D44(&selection, 2);
        return 0;
    }
    memcpy(paths->first, first, firstLength);
    memcpy(paths->second, second, secondLength);
    paths->id = (unsigned int)id << 16;
    int ready = 1;
    paths->state = ready;
    func_088A3D44(&selection, 2);
    return 1;
}
}
