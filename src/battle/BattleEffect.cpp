#include "game/ref.h"
#include "game/addr.h"
#include "game/battle_effect_paths.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_loader_globals.h"
#include "game/battle_effect_paths_funcs.h"
#include "game/battle_funcs.h"
#include "game/chara_assets_funcs.h"
#include "game/dispatch.h"
#include "game/effect_system_funcs.h"
#include "game/field_map_funcs.h"
#include "game/mem_funcs.h"
#include "game/new_size.h"
#include "game/obj_file_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
extern const char s_effect_battle_eb_cmn_efp[25];
}

bool BattleEffect_Open(Addr config)
{
    if (!g_BattleEffectLoader) {
        BattleEffectLoader *loader = 0;
        BattleEffectLoader *battleEffectLoader = (BattleEffectLoader *)Mem_New(944);
        if (battleEffectLoader) {
            BattleEffect_Ctor((Owner *)battleEffectLoader, (Config *)config);
            loader = battleEffectLoader;
        }
        g_BattleEffectLoader = loader;
    }
    return g_BattleEffectLoader != 0;
}

void BattleEffect_Close(void)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffect_Dtor(g_BattleEffectLoader, 3);
    g_BattleEffectLoader = 0;
}

void BattleEffect_StartLoad(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_StartLoad(g_BattleEffectLoader);
}

void BattleEffect_UpdateUnitPacks(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_UpdateUnitPacks(g_BattleEffectLoader);
}

int BattleEffect_IsUnitPacksLoaded(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_IsUnitPacksLoaded(g_BattleEffectLoader);
    return 0;
}

void BattleEffect_RequestCommon(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_RequestCommon(g_BattleEffectLoader);
}

void BattleEffect_UpdateCurrentLoad(void)
{
    if (g_BattleEffectLoader)
        BattleEffect_UpdateLoad(g_BattleEffectLoader);
}

int BattleEffect_IsCommonLoaded(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_IsCommonLoaded(g_BattleEffectLoader);
    return 0;
}

void BattleEffect_ReopenPacks(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_ReopenPacks(g_BattleEffectLoader);
}

void BattleEffect_RequestVs(void)
{
    if (g_BattleEffectLoader)
        Battle_RequestVsPack(g_BattleEffectLoader);
}

int BattleEffect_IsVsLoaded(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_IsVsLoaded((Addr)g_BattleEffectLoader);
    return 0;
}

void BattleEffect_ReleaseVs(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_ReleaseVs(g_BattleEffectLoader);
}

void BattleEffect_RequestField(int map)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_RequestField(g_BattleEffectLoader, map, map);
}

void BattleEffect_RequestHouguFields(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_RequestHouguFields(g_BattleEffectLoader);
}

void BattleEffect_ReleaseField(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_ReleaseField(g_BattleEffectLoader);
}

void BattleEffect_ReleaseHouguFields(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_ReleaseHouguFields(g_BattleEffectLoader);
}

void BattleEffect_RestoreFieldBloom(int slot)
{
    if (!g_BattleEffectLoader)
        return;
    BattleEffectLoader_RestoreFieldBloom(g_BattleEffectLoader, slot, slot);
}

Addr BattleEffect_GetField(Addr slot)
{
    if (!g_BattleEffectLoader)
        return 0;
    return BattleEffectLoader_GetField(g_BattleEffectLoader, slot, slot);
}

void BattleEffect_SetHouguFieldIds(int *ids, int count)
{
    if (!g_BattleEffectLoader)
        return;
    BattleEffectLoader_SetHouguFieldIds(g_BattleEffectLoader, ids, count, count);
}

void BattleEffect_LoadHouguFields(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_LoadHouguFields(g_BattleEffectLoader);
}

int BattleEffect_GetFieldId(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_GetFieldId(g_BattleEffectLoader);
    return -1;
}

int BattleEffect_GetFieldSlot(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_GetFieldSlot(g_BattleEffectLoader);
    return -1;
}

int BattleEffect_GetBaseFieldSlot(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_GetBaseFieldSlot(g_BattleEffectLoader);
    return -1;
}

void BattleEffect_SetFieldSlot(int slot)
{
    if (!g_BattleEffectLoader)
        return;
    BattleEffectLoader_SetFieldSlot(g_BattleEffectLoader, slot, slot);
}

void BattleEffect_SetBaseFieldSlot(int slot)
{
    if (!g_BattleEffectLoader)
        return;
    BattleEffectLoader_SetBaseFieldSlot(g_BattleEffectLoader, slot, slot);
}

GLOBAL_INLINE void *operator new(NewSize size)
{
    return Mem_New(size);
}

struct Item;

struct Item {
    char data[0x80];

    Item() { FieldMap_Ctor((FieldMap *)this); }
};

struct Triple {
    int x, y, z;
};

struct Config {
    int id, kind;
    int a[4], b[4], c[4], d[4], e[4], f[4];
    int mode, flags;
    Triple position;
    int slots[4];
};

struct Owner {
    Config config;
    char state[0x300];
    int current;
    REF(Item) items[3];
    int count, step;
    int indices[2];
    unsigned char active, ready;
};

Owner *BattleEffect_Ctor(Owner *owner, Config *config)
{
    owner->config.id = config->id;
    owner->config.kind = config->kind;
    for (int i = 0; i < 4; ++i)
        owner->config.a[i] = config->a[i];
    for (int i = 0; i < 4; ++i)
        owner->config.b[i] = config->b[i];
    for (int i = 0; i < 4; ++i)
        owner->config.c[i] = config->c[i];
    for (int i = 0; i < 4; ++i)
        owner->config.d[i] = config->d[i];
    for (int i = 0; i < 4; ++i)
        owner->config.e[i] = config->e[i];
    for (int i = 0; i < 4; ++i)
        owner->config.f[i] = config->f[i];
    owner->config.mode = config->mode;
    owner->config.flags = config->flags;
    owner->config.position = config->position;
    for (int i = 0; i < 4; ++i)
        owner->config.slots[i] = config->slots[i];
    BattleEffectPaths_Ctor((BattleEffectPaths *)owner->state);
    owner->current = -1;
    owner->count = 0;
    owner->step = 0;
    owner->active = 0;
    owner->ready = 0;
    for (int i = 0; i < 3; ++i)
        owner->items[i] = 0;
    for (unsigned i = 0; i < 2; ++i)
        owner->indices[i] = -1;
    for (int i = 0; i < 3; ++i)
        owner->items[i] = new Item;
    return owner;
}

struct Particle {
    char pad00[0x7C];
    VTABLE
    VIRTUAL_DTOR(Particle);
};

void BattleEffect_Dtor(BattleEffectLoader *effects, int flags)
{
    if (!effects)
        return;

    int i = 0;
    do {
        Particle *particle = (Particle *)effects->fields[i];
        if (particle) {
            delete particle;
            effects->fields[i] = 0;
        }
        ++i;
    } while (i < 3);

    void *data = ObjFile_FindDataByName(s_effect_battle_eb_cmn_efp, 0, 0);
    if (data)
        EffectSystem_RemovePack((Addr)data);

    BattleEffect_ReleaseHouguFields();
    BattleEffect_ReleaseField();
    Pak_Release((Addr)BattleEffectPaths_GetCommonPak(&effects->paths));
    ObjFile_ReleaseByFlags(0x40000u, 0);
    ObjFile_ReleaseFlag10();
    if (flags & 1)
        Mem_Free(effects);
}

void BattleEffect_UpdateLoad(BattleEffectLoader *loader)
{
    int r0 = Pak_PendingCount();
    if (!(r0 != 0)) {
        Addr data = (Addr)ObjFile_FindDataByName((const char *)&s_effect_battle_eb_cmn_efp, 0, 0);
        if (data != 0) {
            EffectSystem_AddPack(data, 0, 0);
        }
        BattleEffect_RequestHouguFields();
        CharaAssets_Request();
        CharaAssets_Update();
        loader->commonLoaded = 1;
    }
}
