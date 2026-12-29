#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_loader_globals.h"
#include "game/battle_effect_paths_funcs.h"
#include "game/battle_funcs.h"
#include "game/chara_assets_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/field_map_funcs.h"
#include "game/mem_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
extern const char s_effect_battle_eb_cmn_efp[25];
}

bool BattleEffect_Open(int config)
{
    if (!g_BattleEffectLoader) {
        BattleEffectLoader *loader = 0;
        BattleEffectLoader *p = (BattleEffectLoader *)Mem_New(944);
        if (p) {
            BattleEffect_Ctor((Owner *)p, (Config *)config);
            loader = p;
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
    BattleEffect_Dtor((BattleEffects *)g_BattleEffectLoader, 3);
    g_BattleEffectLoader = 0;
}

void BattleEffect_StartLoad(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_StartLoad((BattleEffectLoader *)g_BattleEffectLoader);
}

void BattleEffect_UpdateUnitPacks(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_UpdateUnitPacks((BattleEffectLoader *)g_BattleEffectLoader);
}

int BattleEffect_IsUnitPacksLoaded(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_IsUnitPacksLoaded((BattleEffectLoader *)g_BattleEffectLoader);
    return 0;
}

void BattleEffect_RequestCommon(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_RequestCommon((BattleEffectLoader *)g_BattleEffectLoader);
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
        BattleEffectLoader_ReopenPacks((BattleEffectLoader *)g_BattleEffectLoader);
}

void BattleEffect_RequestVs(void)
{
    if (g_BattleEffectLoader)
        Battle_RequestVsPack((int)g_BattleEffectLoader);
}

int BattleEffect_IsVsLoaded(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_IsVsLoaded((int)g_BattleEffectLoader);
    return 0;
}

void BattleEffect_ReleaseVs(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_ReleaseVs((BattleEffectLoader *)g_BattleEffectLoader);
}

void BattleEffect_RequestField(int map)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_RequestField((void *)g_BattleEffectLoader, map, map);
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
        BattleEffectLoader_ReleaseHouguFields((int)g_BattleEffectLoader);
}

void BattleEffect_RestoreFieldBloom(int p0)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_RestoreFieldBloom((int)g_BattleEffectLoader, p0, p0);
}

int BattleEffect_GetField(int p0)
{
    if (g_BattleEffectLoader == 0) {
        return 0;
    }
    int result = BattleEffectLoader_GetField((void *)g_BattleEffectLoader, p0, p0);
    return result;
}

void BattleEffect_SetHouguFieldIds(int p0, int p1)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_SetHouguFieldIds((int)g_BattleEffectLoader, (unsigned int *)p0, p1, p1);
}

void BattleEffect_LoadHouguFields(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_LoadHouguFields(g_BattleEffectLoader);
}

int BattleEffect_GetFieldId(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_GetFieldId((int)g_BattleEffectLoader);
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

void BattleEffect_SetFieldSlot(int p0)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_SetFieldSlot((void *)g_BattleEffectLoader, p0, p0);
}

void BattleEffect_SetBaseFieldSlot(int p0)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_SetBaseFieldSlot((void *)g_BattleEffectLoader, p0, p0);
}

inline void *operator new(unsigned int size)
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
    Item *items[3];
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
    virtual ~Particle();
};

struct BattleEffects {
    char pad00[0x8C];
    char pak[0x40];
    char padCC[0x2C4];
    Particle *slots[3];
};

void BattleEffect_Dtor(BattleEffects *effects, int flags)
{
    if (!effects)
        return;

    int i = 0;
    do {
        Particle *particle = effects->slots[i];
        if (particle) {
            delete particle;
            effects->slots[i] = 0;
        }
        ++i;
    } while (i < 3);

    void *data = ObjFile_FindDataByName(s_effect_battle_eb_cmn_efp, 0, 0);
    if (data)
        EffectSystem_RemovePack((int)data);

    BattleEffect_ReleaseHouguFields();
    BattleEffect_ReleaseField();
    Pak_Release((int)BattleEffectPaths_GetCommonPak(effects->pak));
    ObjFile_ReleaseByFlags(0x40000u, 0);
    ObjFile_ReleaseFlag10();
    if (flags & 1)
        Mem_Free(effects);
}

struct S1 {
    char pad0[0x3AC];
    unsigned char loaded;
};

void BattleEffect_UpdateLoad(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    int r0 = Pak_PendingCount();
    if (!(r0 != 0)) {
        int r1 = (int)ObjFile_FindDataByName((const char *)(&s_effect_battle_eb_cmn_efp), 0, 0);
        if (r1 != 0) {
            EffectSystem_AddPack(r1, 0, 0);
        }
        BattleEffect_RequestHouguFields();
        CharaAssets_Request();
        CharaAssets_Update();
        p0->loaded = 1;
    }
}
