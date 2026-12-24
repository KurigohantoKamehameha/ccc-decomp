#include "game/funcs.h"
#include "game/protos.h"
#include "game/sg_pack.h"
extern const char *g_SgPackPakExt;
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned int strlen(const char *);
void SgPack_Free(SgPack *s)
{
    char name[128];
    unsigned int length;
    char *tail;
    const char *suffix;
    TexBank_Free(s->imageId >> 16);
    memset(name, 0, sizeof(name));
    length = strlen(s->packPath);
    memcpy(name, s->packPath, length);
    suffix = g_SgPackPakExt;
    tail = name + length;
    memcpy(tail, suffix, strlen(suffix));
    Pak_ReleaseByName(name);
    Pak_Release(name);
    memset(s->texturePath, 0, sizeof(s->texturePath));
    memset(s->packPath, 0, sizeof(s->packPath));
    s->state = 0;
}
