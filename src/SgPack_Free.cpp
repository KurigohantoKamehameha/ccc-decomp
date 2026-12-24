#include "game/sg_pack.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern const char *g_SgPackPakExt;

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
