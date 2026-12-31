#include "game/addr.h"
#include "game/unsized.h"
#include "game/chara_funcs.h"
#include "game/libc_funcs.h"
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
#include "game/chara_ids.h"

extern "C" {
extern const char s_pack_0000_btl_cmn_eft[UNSIZED], s_pack_0001_btl_s_d_mot[UNSIZED], s_pack_0001_btl_s_mot[UNSIZED];

inline bool IsPlayer(int id)
{
    if (id == 0 || id == 1)
        return true;
    return false;
}

inline bool IsServant(int id)
{
    if (id == 17 || id == 18 || id == 19 || id == 20)
        return true;
    return false;
}

inline bool IsSpecial(int id)
{
    if (id == 2 || id == 3 || id == 4 || id == 11 || id == 152)
        return true;
    return false;
}

inline bool SupportsVariant(int id)
{
    if (IsPlayer(id))
        return true;
    if (IsServant(id))
        return true;
    return IsSpecial(id);
}

void BattleEffectLoader_StartLoad(BattleEffectLoader *loader)
{
    char path[64];
    loader->state = 0;
    BattleEffectPaths *paths = &loader->paths;
    BattleEffectPaths_SetCommon(paths, s_pack_0000_btl_cmn_eft);
    for (int i = 0; i < 4; ++i) {
        int id = loader->unitIds[i];
        if (id < 0)
            continue;
        const char *name = Chara_GetName(id);
        if (!name)
            continue;
        int variant = loader->unitVariants[i];
        memset(path, 0, sizeof(path));
        if (SupportsVariant(id) && variant >= 0)
            sprintf(path, s_pack_0001_btl_s_d_mot, name, variant);
        else
            sprintf(path, s_pack_0001_btl_s_mot, name);
        BattleEffectPaths_SetUnit(paths, path, i);
    }
}
}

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
    Addr common = (Addr)BattleEffectPaths_GetCommon(&loader->paths);
    Pak_Request((const char *)common, 0, -1, 0, 0);
}

unsigned char BattleEffectLoader_IsCommonLoaded(BattleEffectLoader *loader)
{
    return loader->commonLoaded;
}

void BattleEffectLoader_ReopenPacks(BattleEffectLoader *loader)
{
    for (int i = 0; i < 4; i++) {
        const char *path = BattleEffectPaths_GetUnit(&loader->paths, i);
        if (path)
            Pak_Open(path, 0x40000, -1, (Addr)BattleMem_New, (Addr)BattleMem_Free);
    }
}

int BattleEffectLoader_IsVsLoaded(Addr a)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void BattleEffectLoader_ReleaseVs(BattleEffectLoader *loader)
{
    Addr vsPak = (Addr)BattleEffectPaths_GetVsPak(&loader->paths);
    Pak_Release(vsPak);
}

void BattleEffectLoader_RequestField(BattleEffectLoader *loader, int map, int unused)
{
    if (!loader->fields[0])
        return;
    FieldMap_RequestPak(loader->fields[0], map);
}

void BattleEffectLoader_RequestHouguFields(BattleEffectLoader *loader)
{
    int i;
    int k;
    for (i = 1; i < 3; i++) {
        if (loader->fields[i] && (k = BattleEffectLoader_FindHouguFieldId((Addr)loader, i != 1)) != -1)
            FieldMap_RequestPak(loader->fields[i], k);
    }
}

void BattleEffectLoader_ReleaseField(BattleEffectLoader *loader)
{
    if (loader->fields[0] == 0) {
        return;
    }
    FieldMap_ReleasePak(loader->fields[0]);
}

Addr BattleEffectLoader_GetField(BattleEffectLoader *loader, Addr slot, Addr unused)
{
    if (slot < 0)
        return 0;
    if (slot >= 3)
        return 0;
    return (Addr)loader->fields[slot];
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
        return BattleEffectLoader_FindHouguFieldId((Addr)loader, 0);
    if (slot == 2)
        return BattleEffectLoader_FindHouguFieldId((Addr)loader, 1);
    return -1;
}

int BattleEffectLoader_GetFieldSlot(BattleEffectLoader *loader)
{
    return loader->fieldSlot;
}

int BattleEffectLoader_GetBaseFieldSlot(BattleEffectLoader *loader)
{
    return loader->baseFieldSlot;
}

void BattleEffectLoader_SetFieldSlot(BattleEffectLoader *loader, int slot, int unused)
{
    loader->fieldSlot = slot;
}

void BattleEffectLoader_SetBaseFieldSlot(BattleEffectLoader *loader, int slot, int unused)
{
    loader->baseFieldSlot = slot;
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

void BattleEffectLoader_LoadHouguFields(BattleEffectLoader *loader)
{
    if (!loader->houguFieldsLoaded) {
        unsigned int i;
        void *p;
        for (i = 0; i < 2; i++) {
            int id = loader->houguFieldIds[i];
            if (id >= 0) {
                if (id == 0xAA || id == 0xAB || id == 0xAC || id == 0xAD || id == 0xAE || id == 0xAF) {
                    BattleEffect_SetFieldSlot(i + 1);
                    p = (void *)BattleEffect_GetField(i + 1);
                    if (p)
                        FieldMap_Load(p, loader->houguFieldIds[i], 0, 0);
                }
            }
        }
        BattleEffect_SetFieldSlot(0);
        p = (void *)BattleEffect_GetField(0);
        if (p)
            FieldMap_RestoreBloom((FieldMap *)p);
        loader->houguFieldsLoaded = 1;
    }
}

short BattleEffectLoader_FindHouguFieldId(Addr unused, int slot)
{
    Battle *battle = Battle_Get();
    int *id;
    int i;
    if (battle) {
        int *p;
        id = &battle->battleId;
        i = 0;
        p = id + 2;
        for (; i < 4; i++, p++) {
            int id = *p;
            if (id != -1 && i == slot) {
                if (id == CHARA_SABER)
                    return 0xAA;
                if (id == CHARA_ARCHER)
                    return 0xAB;
                if (id == CHARA_CASTER)
                    return 0xAC;
                if (id == CHARA_GILGAMESH)
                    return 0xAD;
                if (id == CHARA_ARCHER_3)
                    return 0xAE;
                if (id == CHARA_CASTER_3)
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
