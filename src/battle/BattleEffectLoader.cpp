#include "game/battle.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_paths.h"
#include "game/battle_effect_paths_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_mem_funcs.h"
#include "game/field_map.h"
#include "game/field_map_funcs.h"
#include "game/pak_funcs.h"

void BattleEffectLoader_UpdateUnitPacks(BattleEffectLoader *loader)
{
    switch (loader->state) {
    case 0: {
        BattleEffect_RequestField(loader->fieldId);
        unsigned flags = 0x10;
        int i = 0;
        for (; i < 4; ++i) {
            char *path = BattleEffectPaths_GetUnit(&loader->paths, i);
            if (path)
                Pak_Request(path, flags, -1, 0, 0);
        }
        ++loader->state;
        break;
    }
    case 1:
        if (!Pak_PendingCount())
            loader->state = 2;
        break;
    case 2:
        if (!Pak_PendingCount()) {
            int i = 0;
            for (; i < 4; ++i) {
                char *path = BattleEffectPaths_GetUnit(&loader->paths, i);
                if (path)
                    Pak_Request(path, 0x40000, -1, (void *(*)(int, int))BattleMem_New, BattleMem_Free);
            }
            ++loader->state;
        }
        break;
    case 3:
        if (!Pak_PendingCount())
            ++loader->state;
        break;
    case 4:
        break;
    }
}

int BattleEffectLoader_IsUnitPacksLoaded(BattleEffectLoader *loader)
{
    return ((unsigned int)(loader->state ^ 4) < 1);
}

void BattleEffectLoader_RequestCommon(BattleEffectLoader *loader)
{
    int r0 = (int)BattleEffectPaths_GetCommon(&loader->paths);
    Pak_Request((const char *)r0, 0, -1, 0, 0);
}

struct S {
    char pad[0x3AC];
    unsigned char v;
};

unsigned char BattleEffectLoader_IsCommonLoaded(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}

void BattleEffectLoader_ReopenPacks(BattleEffectLoader *loader)
{
    int iVar1;
    int iVar2;

    iVar2 = 0;
    do {
        iVar1 = (int)BattleEffectPaths_GetUnit(&loader->paths, iVar2);
        if (iVar1 != 0) {
            Pak_Open((const char *)iVar1, 0x40000, 0xffffffff, (int)BattleMem_New, (int)BattleMem_Free);
        }
        iVar2 = iVar2 + 1;
    } while (iVar2 < 4);
}

int BattleEffectLoader_IsVsLoaded(int a)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void BattleEffectLoader_ReleaseVs(BattleEffectLoader *loader)
{
    int r0 = (int)BattleEffectPaths_GetVsPak(((char *)&loader->paths));
    Pak_Release(r0);
}

struct S1 {
    char pad0[0x390];
    int fields;
};

void BattleEffectLoader_RequestField(void *p0Arg, int map, int arg2)
{
    S1 *p0 = (S1 *)p0Arg;
    if (p0->fields == 0) {
        return;
    }
    FieldMap_RequestPak((FieldMap *)p0->fields, map);
}

typedef struct O {
    char p[0x390];
    void *slot[3];
} O;

void BattleEffectLoader_RequestHouguFields(void *loader)
{
    int i;
    int k;
    for (i = 1; i < 3; i++) {
        if (((O *)loader)->slot[i] && (k = BattleEffectLoader_FindHouguFieldId((int)((O *)loader), i != 1)) != -1)
            FieldMap_RequestPak((FieldMap *)(((O *)loader)->slot[i]), k);
    }
}

void BattleEffectLoader_ReleaseField(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    if (p0->fields == 0) {
        return;
    }
    FieldMap_ReleasePak((FieldMap *)p0->fields);
}

struct GetFieldView {
    char pad0[0x390];
    int fields[1];
};

int BattleEffectLoader_GetField(void *p0Arg, int p1, int arg2)
{
    GetFieldView *p0 = (GetFieldView *)p0Arg;
    if (p1 < 0) {
        return 0;
    }
    if ((p1 < 3) == 0) {
        return 0;
    }
    return p0->fields[p1];
}

unsigned int BattleEffectLoader_GetFieldId(BattleEffectLoader *loader)
{
    int slot = loader->fieldSlot;
    if (slot == 0) {
        if (loader->fields[0] == 0)
            return -1;
        return loader->fields[0]->mapId;
    }
    if (slot == 1)
        return BattleEffectLoader_FindHouguFieldId((int)loader, 0);
    if (slot == 2)
        return BattleEffectLoader_FindHouguFieldId((int)loader, 1);
    return -1;
}

struct GetFieldSlotView {
    char pad[0x39C];
    int v;
};

int BattleEffectLoader_GetFieldSlot(void *sArg)
{
    GetFieldSlotView *loader = (GetFieldSlotView *)sArg;
    return loader->v;
}

struct GetBaseFieldSlotView {
    char pad[0x3A0];
    int v;
};

int BattleEffectLoader_GetBaseFieldSlot(void *sArg)
{
    GetBaseFieldSlotView *loader = (GetBaseFieldSlotView *)sArg;
    return loader->v;
}

struct SetFieldSlotView {
    char pad[0x39C];
    int v;
};

void BattleEffectLoader_SetFieldSlot(void *sArg, int x, int arg2)
{
    SetFieldSlotView *loader = (SetFieldSlotView *)sArg;
    loader->v = x;
}

struct SetBaseFieldSlotView {
    char pad[0x3A0];
    int v;
};

void BattleEffectLoader_SetBaseFieldSlot(void *sArg, int x, int arg2)
{
    SetBaseFieldSlotView *loader = (SetBaseFieldSlotView *)sArg;
    loader->v = x;
}

void BattleEffectLoader_SetHouguFieldIds(BattleEffectLoader *loader, int *ids, unsigned int count, int unused)
{
    if (ids) {
        if (count > 2)
            count = 2;
        for (int i = 0; i < (int)count; i++)
            loader->houguFieldIds[i] = ids[i];
    }
}

typedef struct LoadHouguFieldsView {
    char p[0x3A4];
    int ids[2];
    char x;
    unsigned char done;
} LoadHouguFieldsView;

void BattleEffectLoader_LoadHouguFields(void *s)
{
    if (!((LoadHouguFieldsView *)s)->done) {
        unsigned int i;
        void *p;
        for (i = 0; i < 2; i++) {
            int id = ((LoadHouguFieldsView *)s)->ids[i];
            if (id >= 0) {
                if (id == 0xAA || id == 0xAB || id == 0xAC || id == 0xAD || id == 0xAE || id == 0xAF) {
                    BattleEffect_SetFieldSlot(i + 1);
                    p = (void *)BattleEffect_GetField(i + 1);
                    if (p)
                        FieldMap_Load(p, ((LoadHouguFieldsView *)s)->ids[i], 0, 0);
                }
            }
        }
        BattleEffect_SetFieldSlot(0);
        p = (void *)BattleEffect_GetField(0);
        if (p)
            FieldMap_RestoreBloom((FieldMap *)p);
        ((LoadHouguFieldsView *)s)->done = 1;
    }
}

typedef struct Slots {
    char p[8];
    int id[4];
} Slots;

short BattleEffectLoader_FindHouguFieldId(int unused, int slot)
{
    Battle *battle = Battle_Get();
    Slots *slots;
    int i;
    if (battle) {
        int *p;
        slots = ((Slots *)&battle->battleId);
        i = 0;
        p = slots->id;
        for (; i < 4; i++, p++) {
            int id = *p;
            if (id != -1 && i == slot) {
                if (id == 0x11)
                    return 0xAA;
                if (id == 0x12)
                    return 0xAB;
                if (id == 0x13)
                    return 0xAC;
                if (id == 0x14)
                    return 0xAD;
                if (id == 0x21)
                    return 0xAE;
                if (id == 0x2D)
                    return 0xAF;
            }
        }
    }
    return -1;
}

void BattleEffectLoader_ReleaseHouguFields(BattleEffectLoader *loader)
{
    int i;
    for (i = 1; i < 3; i++) {
        if (loader->fields[i])
            FieldMap_ReleasePak(loader->fields[i]);
    }
}

void BattleEffectLoader_RestoreFieldBloom(BattleEffectLoader *loader, int slot, int unused)
{
    if (slot >= 0 && slot < 3) {
        FieldMap *field = loader->fields[slot];
        if (field)
            FieldMap_RestoreBloom(field);
    }
}
