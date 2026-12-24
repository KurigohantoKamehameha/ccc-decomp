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
    if (ready && asset->f0) {
        char path[256];
        memset(path, 0, sizeof(path));
        unsigned int length = strlen(asset->f0);
        memcpy(path, asset->f0, length);
        const char *suffix = g_SgAssetPakExt;
        char *end = path + length;
        unsigned int suffixLength = strlen(suffix);
        memcpy(end, suffix, suffixLength);
        Pak_Release(path);
    }

    if (asset->f14 != none) {
        TexBank_Free(asset->f14);
    }
    asset->f14 = none;
    asset->f8 = none;
    asset->f10 = 0;
    asset->f4 = 0;
    asset->f0 = 0;
    asset->f18 = 0;
}
