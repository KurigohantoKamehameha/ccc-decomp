#include "game/funcs.h"
typedef struct {
    const char *basePath;
    void *data;
    int index;
    char padC[4];
    int field10;
    int textureBank;
    unsigned char active;
} Asset;

extern const char *g_SgAssetPakExt;
extern int SgAsset_IsLoaded(Asset *);
extern unsigned int strlen(const char *);
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);

void SgAsset_Release(Asset *asset)
{
    int ready = SgAsset_IsLoaded(asset);
    int none = -1;
    if (ready && asset->basePath) {
        char path[256];
        memset(path, 0, sizeof(path));
        unsigned int length = strlen(asset->basePath);
        memcpy(path, asset->basePath, length);
        const char *suffix = g_SgAssetPakExt;
        char *end = path + length;
        unsigned int suffixLength = strlen(suffix);
        memcpy(end, suffix, suffixLength);
        Pak_Release(path);
    }

    if (asset->textureBank != none) {
        TexBank_Free(asset->textureBank);
    }
    asset->textureBank = none;
    asset->index = none;
    asset->field10 = 0;
    asset->data = 0;
    asset->basePath = 0;
    asset->active = 0;
}
