#include "game/funcs.h"
#include "game/sg.h"
extern const char *g_SgAssetPakExt;
extern int SgAsset_IsLoaded(SgAsset *);
extern unsigned int strlen(const char *);
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);

void SgAsset_Release(SgAsset *asset)
{
    int ready = SgAsset_IsLoaded(asset);
    int none = -1;
    if (ready && asset->pakName) {
        char path[256];
        memset(path, 0, sizeof(path));
        unsigned int length = strlen(asset->pakName);
        memcpy(path, asset->pakName, length);
        const char *suffix = g_SgAssetPakExt;
        char *end = path + length;
        unsigned int suffixLength = strlen(suffix);
        memcpy(end, suffix, suffixLength);
        Pak_Release(path);
    }

    if (asset->bank != none) {
        TexBank_Free(asset->bank);
    }
    asset->bank = none;
    asset->kind = none;
    asset->step = 0;
    asset->txbName = 0;
    asset->pakName = 0;
    asset->loaded = 0;
}
