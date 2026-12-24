#include "game/funcs.h"
#include "game/protos.h"
#include "game/sg_pack.h"

extern "C" {
extern const char *g_SgPackPakExt;
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned int strlen(const char *);

void SgPack_Free(SgPack *pack)
{
    char name[128];
    unsigned int length;
    char *tail;
    const char *suffix;
    TexBank_Free(pack->imageId >> 16);
    memset(name, 0, sizeof(name));
    length = strlen(pack->packPath);
    memcpy(name, pack->packPath, length);
    suffix = g_SgPackPakExt;
    tail = name + length;
    memcpy(tail, suffix, strlen(suffix));
    Pak_ReleaseByName((int)name);
    Pak_Release((int)name);
    memset(pack->texturePath, 0, sizeof(pack->texturePath));
    memset(pack->packPath, 0, sizeof(pack->packPath));
    pack->state = 0;
}
}
