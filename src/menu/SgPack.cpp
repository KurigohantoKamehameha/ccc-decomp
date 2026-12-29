#include "game/sg_pack.h"
#include "game/asset_selection.h"
#include "game/libc_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/mem_funcs.h"
#include "game/pak_funcs.h"
#include "game/sg_entry_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/sg_pack_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/sg_list_funcs.h"

extern "C" {
extern const char *g_SgPackPakExt;
}

bool SgPack_Create(void)
{
    if (!g_SgPack) {
        struct SgPack *sgPack = 0;
        struct SgPack *created = (struct SgPack *)Mem_New(0x108);
        if (created) {
            SgPack_Ctor(created);
            sgPack = created;
        }
        g_SgPack = sgPack;
    }
    return g_SgPack != 0;
}

void SgPack_Delete(void)
{
    if (g_SgPack == 0) {
        return;
    }
    SgPack_Dtor((void *)g_SgPack, 3);
    g_SgPack = 0;
}

void SgPack_Update(void)
{
    if (g_SgPack)
        SgPack_UpdateLoad((SgPack *)g_SgPack);
}

int SgPack_Request(void)
{
    if (g_SgPack)
        return SgPack_StartLoad((SgPack *)g_SgPack);
    return 0;
}

void SgPack_Release(void)
{
    if (g_SgPack)
        SgPack_Free((SgPack *)g_SgPack);
}

int SgPack_IsLoaded(void)
{
    if (g_SgPack)
        return SgPack_IsReady((SgPack *)g_SgPack);
    return 0;
}

int SgPack_GetImage(void)
{
    if (g_SgPack)
        return SgPack_GetImageId((SgPack *)g_SgPack);
    return -1;
}

void *SgPack_Ctor(SgPack *pack)
{
    pack->imageId = -1;
    pack->state = 0;
    memset(pack, 0, 0x80);
    memset((SgPack *)((char *)&pack->texturePath), 0, 0x80);
    return pack;
}

void SgPack_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void SgPack_UpdateLoad(SgPack *pack)
{
    switch (pack->state) {
    case 4:
        break;
    case 1:
        if (!Pak_Request((const char *)pack, 0, -1, 0, 0)) {
            pack->state = 0;
            SgPack_Release();
        } else
            pack->state++;
        break;
    case 2:
        if (!Pak_PendingCount())
            pack->state++;
        break;
    case 3:
        if (TexBank_Load(pack->texturePath, pack->imageId >> 16, 0))
            pack->state++;
        break;
    }
}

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

int SgPack_IsReady(SgPack *pack)
{
    return ((unsigned int)(pack->state ^ 4) < 1);
}

int SgPack_GetImageId(SgPack *pack)
{
    return pack->imageId;
}
