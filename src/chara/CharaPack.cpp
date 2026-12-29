#include "game/array_funcs.h"
#include "game/actor_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_pack_entry.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/chara_pack_funcs.h"
#include "game/character_data.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/vec.h"

extern "C" {
extern const char s_pack_chara_pack_s_1d_pak[1], s_pack_chara_pack_s_1d_1d_pak[1], s_pack_chara_pack_s_d_pak[1],
    s_pack_chara_pack_s_pak[1], s_pack_chara_pack_s_d_pak_2[1], s_pack_chara_pack_ner_2_pak[1],
    s_pack_chara_pack_emi_2_pak[1], s_pack_chara_pack_emi_3_pak[1], s_pack_chara_pack_tam_2_pak[1],
    s_pack_chara_pack_tam_3_pak[1], s_pack_chara_pack_rin_2_pak[1], s_pack_chara_pack_gil_2_pak[1],
    s_pack_chara_pack_gaw_2_pak[1], s_pack_chara_pack_rob_2_pak[1], s_pack_chara_pack_s_1d_1d[1],
    s_pack_chara_pack_s_d[1], s_pack_chara_pack_s_d_2[1], s_pack_chara_pack_ner_2[1], s_pack_chara_pack_emi_2[1],
    s_pack_chara_pack_emi_3[1], s_pack_chara_pack_tam_2[1], s_pack_chara_pack_tam_3[1], s_pack_chara_pack_rin_2[1],
    s_pack_chara_pack_gil_2[1], s_pack_chara_pack_gaw_2[1], s_pack_chara_pack_rob_2[1];
extern char s_pack_chara_pack_s_1d[1], s_pack_chara_pack_s[1];
}

int CharaPack_IsRequestComplete(CharaPackInfo *info)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

struct CharaPackView {
    char pad00[0x7C];
    int kind;
    char pad80[8];
    int id, sub;
    char pad90[0x1E];
    unsigned char busy;
};

void CharaPack_Release(CharaPackView *charaPack)
{
    char name[0x100];
    char extra[0x80];
    memset(name, 0, 0xFF);
    memset(extra, 0, 0x80);
    if (charaPack->id != -1) {
        sprintf(name, s_pack_chara_pack_s_1d_pak, charaPack->kind[g_CharaNames], charaPack->id);
        if (charaPack->kind == 0 || charaPack->kind == 1) {
            if (charaPack->sub != 1)
                sprintf(
                    extra, s_pack_chara_pack_s_1d_1d_pak, charaPack->kind[g_CharaNames], charaPack->id, charaPack->sub);
        }
    } else if (charaPack->kind == CHARA_ROBIN) {
        if (charaPack->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak, charaPack->kind[g_CharaNames], charaPack->sub);
        else
            sprintf(name, s_pack_chara_pack_s_pak, charaPack->kind[g_CharaNames]);
    } else if (charaPack->kind == 0x2A) {
        sprintf(name, s_pack_chara_pack_ner_2_pak);
    } else if (charaPack->kind == CHARA_ARCHER_2) {
        sprintf(name, s_pack_chara_pack_emi_2_pak);
    } else if (charaPack->kind == CHARA_ARCHER_3) {
        sprintf(name, s_pack_chara_pack_emi_3_pak);
    } else if (charaPack->kind == CHARA_CASTER_2) {
        sprintf(name, s_pack_chara_pack_tam_2_pak);
    } else if (charaPack->kind == CHARA_CASTER_3) {
        sprintf(name, s_pack_chara_pack_tam_3_pak);
    } else if (charaPack->kind == 0xA) {
        sprintf(name, s_pack_chara_pack_rin_2_pak);
    } else if (charaPack->kind == CHARA_GILGAMESH_2) {
        sprintf(name, s_pack_chara_pack_gil_2_pak);
    } else if (charaPack->kind == CHARA_GAWAIN_2) {
        sprintf(name, s_pack_chara_pack_gaw_2_pak);
    } else if (charaPack->kind == CHARA_ROBIN_2) {
        sprintf(name, s_pack_chara_pack_rob_2_pak);
    } else {
        if (charaPack->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak_2, charaPack->kind[g_CharaNames], charaPack->sub);
        else
            sprintf(name, s_pack_chara_pack_s_pak, charaPack->kind[g_CharaNames]);
    }
    if (!charaPack->busy) {
        Pak_ReleaseByName((int)name);
        Pak_Release((int)name);
        if (strlen(extra) != 0) {
            Pak_ReleaseByName((int)extra);
            Pak_Release((int)extra);
        }
    }
}

void CharaPack_Release2(CharaPackEntry *charaPackEntry)
{
    char name[0x100];
    char extra[0x80];
    memset(name, 0, 0xFF);
    memset(extra, 0, 0x80);
    if (((CharaPackEntry *)charaPackEntry)->fields.costume != -1) {
        sprintf(name, s_pack_chara_pack_s_1d_pak, ((CharaPackEntry *)charaPackEntry)->fields.secondaryId[g_CharaNames],
            ((CharaPackEntry *)charaPackEntry)->fields.costume);
        if (((CharaPackEntry *)charaPackEntry)->fields.secondaryId == 0 || ((CharaPackEntry *)charaPackEntry)->fields.secondaryId == 1) {
            if (((CharaPackEntry *)charaPackEntry)->fields.variant != 1)
                sprintf(extra, s_pack_chara_pack_s_1d_1d_pak, ((CharaPackEntry *)charaPackEntry)->fields.secondaryId[g_CharaNames],
                    ((CharaPackEntry *)charaPackEntry)->fields.costume, ((CharaPackEntry *)charaPackEntry)->fields.variant);
        }
    } else if (((CharaPackEntry *)charaPackEntry)->fields.secondaryId == CHARA_ROBIN) {
        if (((CharaPackEntry *)charaPackEntry)->fields.variant != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak, ((CharaPackEntry *)charaPackEntry)->fields.secondaryId[g_CharaNames],
                ((CharaPackEntry *)charaPackEntry)->fields.variant);
        else
            sprintf(name, s_pack_chara_pack_s_pak, ((CharaPackEntry *)charaPackEntry)->fields.secondaryId[g_CharaNames]);
    } else if (((CharaPackEntry *)charaPackEntry)->fields.secondaryId == 0x2A) {
        sprintf(name, s_pack_chara_pack_ner_2_pak);
    } else if (((CharaPackEntry *)charaPackEntry)->fields.secondaryId == CHARA_ARCHER_2) {
        sprintf(name, s_pack_chara_pack_emi_2_pak);
    } else if (((CharaPackEntry *)charaPackEntry)->fields.secondaryId == CHARA_ARCHER_3) {
        sprintf(name, s_pack_chara_pack_emi_3_pak);
    } else if (((CharaPackEntry *)charaPackEntry)->fields.secondaryId == CHARA_CASTER_2) {
        sprintf(name, s_pack_chara_pack_tam_2_pak);
    } else if (((CharaPackEntry *)charaPackEntry)->fields.secondaryId == CHARA_CASTER_3) {
        sprintf(name, s_pack_chara_pack_tam_3_pak);
    } else if (((CharaPackEntry *)charaPackEntry)->fields.secondaryId == 0xA) {
        sprintf(name, s_pack_chara_pack_rin_2_pak);
    } else if (((CharaPackEntry *)charaPackEntry)->fields.secondaryId == CHARA_GILGAMESH_2) {
        sprintf(name, s_pack_chara_pack_gil_2_pak);
    } else if (((CharaPackEntry *)charaPackEntry)->fields.secondaryId == CHARA_GAWAIN_2) {
        sprintf(name, s_pack_chara_pack_gaw_2_pak);
    } else if (((CharaPackEntry *)charaPackEntry)->fields.secondaryId == CHARA_ROBIN_2) {
        sprintf(name, s_pack_chara_pack_rob_2_pak);
    } else {
        if (((CharaPackEntry *)charaPackEntry)->fields.variant != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak_2, ((CharaPackEntry *)charaPackEntry)->fields.secondaryId[g_CharaNames],
                ((CharaPackEntry *)charaPackEntry)->fields.variant);
        else
            sprintf(name, s_pack_chara_pack_s_pak, ((CharaPackEntry *)charaPackEntry)->fields.secondaryId[g_CharaNames]);
    }
    Pak_ReleaseByName((int)name);
    Pak_Release((int)name);
    if (strlen(extra) != 0) {
        Pak_ReleaseByName((int)extra);
        Pak_Release((int)extra);
    }
}

void CharaPack_RequestByName(int param_1, int param_2, int param_3)
{
    unsigned char auStack_110[256];
    memset(auStack_110, 0, 0xff);
    if (!(param_3 == (-1))) {
        sprintf((char *)auStack_110, s_pack_chara_pack_s_1d, (param_2 * 5) + 0x8b64458,
            *((unsigned int *)(param_1 + 0x88)));
    } else {
        sprintf((char *)auStack_110, s_pack_chara_pack_s, ((*((int *)(param_1 + 0x7c))) * 5) + 0x8b64458);
    }
    *((int *)(param_1 + 0x7c)) = param_2;
    *((unsigned char *)(param_1 + 0xaf)) = 1;
    CharaPack_Request((CharaPackInfo *)param_1);
    *((unsigned int *)(param_1 + 0x70)) = 2;
}

void CharaPack_CreateEntries(void)
{
    g_CharaPackEntries = (CharaPackEntry *)__vec_new(0, 50, sizeof(CharaPackEntry), CharaPackEntry_Ctor);
}

struct E {
    int state;
    char pad[0xC0 - 4];
};

void CharaPack_UpdateAll(void)
{
    for (int i = 0; i < 50; i++) {
        E *e = &((E *)g_CharaPackEntries)[i];
        if (e->state == 1)
            CharaPackEntry_Update((CharaPackInfo *)e);
    }
}

void CharaPack_Spawn(int a, int b, int character, int kind, int f, int g, unsigned char h, int i, int j, int k,
    int variant, int m, int spawn, unsigned char o, unsigned char p, unsigned char immediate, unsigned char skipPack,
    unsigned char s, unsigned char t)
{
    for (int x = 0; x < 50; x++) {
        CharaPackEntry *e = (CharaPackEntry *)&g_CharaPackEntries[x];
        if (e->fields.data == 0) {
            CharaPackEntry_Setup((CharaPackInfo *)e, a, b, character, kind, f, g, h, i, j, k, variant, m, spawn, o, p,
                immediate, skipPack, s, t);
            break;
        }
    }
}

void CharaPack_ResetAll(void)
{
    CharaPackEntry *entry = 0;
    for (int i = 0; i < 50; i++) {
        entry = &g_CharaPackEntries[i];
        if (entry->fields.data) {
            CharaPack_Release2(entry);
            CharaPackEntry tmp;
            CharaPackEntry_Ctor((CharaPackInfo *)&tmp);
            *entry = tmp;
            CharaPackEntry_Dtor((CharaPackInfo *)&tmp, 2);
        }
    }
}

typedef struct Block {
    int words[2];
} Block;

typedef union Release2ByCharaIdEntry {
    struct {
        void *data;
        char pad[0x74];
        int id1, id2;
    } fields;

    Block blocks[24];
} Release2ByCharaIdEntry;

void CharaPack_Release2ByCharaId(int id)
{
    Release2ByCharaIdEntry tmp;
    int i = 0;
    Release2ByCharaIdEntry *entry = (Release2ByCharaIdEntry *)(g_CharaPackEntries + i);
    do {
        Release2ByCharaIdEntry *current = entry;
        if (current->fields.id2 == id && current->fields.data) {
            CharaPack_Release2((CharaPackEntry *)current);
            CharaPackEntry_Ctor((CharaPackInfo *)&tmp);
            *entry = tmp;
            CharaPackEntry_Dtor((CharaPackInfo *)&tmp, 2);
            break;
        }
        ++i;
        ++entry;
    } while (i < 50);
}

void CharaPack_ResetBySecondaryId(int id)
{
    CharaPackEntry tmp;
    CharaPackEntry *current = 0;
    int i = 0;
    CharaPackEntry *entry = g_CharaPackEntries + i;
    do {
        current = entry;
        if (current->fields.secondaryId == id && current->fields.data) {
            CharaPackEntry_Ctor((CharaPackInfo *)&tmp);
            *entry = tmp;
            CharaPackEntry_Dtor((CharaPackInfo *)&tmp, 2);
            break;
        }
        ++i;
        ++entry;
    } while (i < 50);
}

typedef union ReleaseByCharaIdEntry {
    struct {
        void *data;
        char pad[0x74];
        int id1, id2;
    } fields;

    Block blocks[24];
} ReleaseByCharaIdEntry;

void CharaPack_ReleaseByCharaId(int id)
{
    ReleaseByCharaIdEntry tmp;
    int i = 0;
    ReleaseByCharaIdEntry *entry = (ReleaseByCharaIdEntry *)(g_CharaPackEntries + i);
    do {
        ReleaseByCharaIdEntry *current = entry;
        if (current && current->fields.id2 == id && current->fields.data) {
            CharaPack_Release((CharaPackView *)current);
            CharaPackEntry_Ctor((CharaPackInfo *)&tmp);
            *entry = tmp;
            CharaPackEntry_Dtor((CharaPackInfo *)&tmp, 2);
            break;
        }
        ++i;
        ++entry;
    } while (i < 50);
}

typedef union ReleaseByKindEntry {
    struct {
        void *data;
        char pad[0x74];
        int id1, id2;
    } fields;

    Block blocks[24];
} ReleaseByKindEntry;

void CharaPack_ReleaseByKind(int id)
{
    ReleaseByKindEntry tmp;
    int i = 0;
    ReleaseByKindEntry *entry = (ReleaseByKindEntry *)(g_CharaPackEntries + i);
    do {
        ReleaseByKindEntry *current = entry;
        if (current->fields.data && current->fields.id1 == id) {
            CharaPack_Release((CharaPackView *)current);
            CharaPackEntry_Ctor((CharaPackInfo *)&tmp);
            *entry = tmp;
            CharaPackEntry_Dtor((CharaPackInfo *)&tmp, 2);
            break;
        }
        ++i;
        ++entry;
    } while (i < 50);
}

struct UnloadByCharaIdE {
    int data;
    char p[0x78];
    int id;
    char q[0xC0 - 0x80];
};

void CharaPack_UnloadByCharaId(int id)
{
    int i;
    for (i = 0; i < 50; i++) {
        struct UnloadByCharaIdE *e = &((UnloadByCharaIdE *)g_CharaPackEntries)[i];
        if (e->data && e->id == id)
            CharaPack_Release((CharaPackView *)e);
    }
}

void CharaPack_ReloadByName(const char *name)
{
    CharaPackEntry *entry = 0;
    for (int i = 0; i < 50; ++i) {
        entry = &g_CharaPackEntries[i];
        if (entry->fields.data) {
            if (!strcmp(entry->fields.name, name)) {
                CharaPackEntry_Reload((CharaPackInfo *)entry);
                break;
            }
            if (!strcmp(entry->fields.alias, name)) {
                CharaPackEntry_Reload((CharaPackInfo *)entry);
                break;
            }
        }
    }
}

int CharaPack_HasCharaId(int id)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = g_CharaPackEntries + i;
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.secondaryId == id) {
            return 1;
        }
        ++i;
        ++cursor;
    } while (i < 50);
    return 0;
}

typedef struct SetAliasByIdE SetAliasByIdE;

struct SetAliasByIdE {
    int used;
    void *obj;
    char p0[0x50 - 8];
    struct Vec3W v;
    char p1[0x78 - 0x60];
    int id;
    char p2[0x9C - 0x7C];
    int val;
    char p3[0xAC - 0xA0];
    unsigned char dirty;
    char p4[0xC0 - 0xAD];
};

void CharaPack_SetAliasById(int id, int *a)
{
    for (int i = 0; i < 50; i++) {
        struct SetAliasByIdE *e = (SetAliasByIdE *)&g_CharaPackEntries[i];
        if (e->used && (e->id == id)) {
            CharaPackEntry_SetAlias((CharaPackInfo *)e, (int)a);
            do {
            } while (0);
            return;
        }
    }
}

void CharaPack_SetPosition(int id, const CharaPackVector *value)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = g_CharaPackEntries + i;
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.id == id) {
            entry->fields.position = *value;
            entry->fields.positionDirty = 1;
            if (entry->fields.obj)
                Actor_SetPosVec((Actor *)entry->fields.obj, value);
            return;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}

void CharaPack_SetRotation(int id, const CharaPackVector *value)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = g_CharaPackEntries + i;
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.id == id) {
            entry->fields.rotation = *value;
            entry->fields.rotationDirty = 1;
            if (entry->fields.obj)
                Actor_SetRotationVec((Actor *)entry->fields.obj, value);
            return;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}

void CharaPack_SetBattleEnemyId(int id, int value)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = (CharaPackEntry *)(g_CharaPackEntries + i);
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.id == id) {
            entry->fields.battleEnemyId = value;
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}

void CharaPack_SetScriptMarker(int id, int value)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = (CharaPackEntry *)(g_CharaPackEntries + i);
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.id == id) {
            entry->fields.scriptMarker = value;
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}

unsigned char CharaPack_GetAltData(int id)
{
    unsigned char result = 0;
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = (CharaPackEntry *)(g_CharaPackEntries + i);
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.secondaryId == id) {
            result = entry->fields.immediate;
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
    return result;
}

void CharaPack_RequestNew(const char *name, int a)
{
    for (int i = 0; i < 50; i++) {
        CharaPackEntry *entry = (CharaPackEntry *)&g_CharaPackEntries[i];
        if (!entry->fields.data) {
            entry->fields.data = (void *)1;
            CharaPack_RequestByName((int)entry, (int)name, a);
            do {
            } while (0);
            return;
        }
    }
}

void CharaPack_SaveTransformById(int id)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = (CharaPackEntry *)(g_CharaPackEntries + i);
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.id == id) {
            CharaPackEntry_SaveTransform((CharaPackInfo *)entry);
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}

CharaPackEntry *CharaPack_FindByCharaId(int id)
{
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = g_CharaPackEntries + i;
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.secondaryId == id) {
            return entry;
        }
        ++i;
        ++cursor;
    } while (i < 50);
    return 0;
}

void CharaPack_Request(CharaPackInfo *info)
{
    char name[0x100];
    char extra[0x80];
    memset(name, 0, 0xFF);
    memset(extra, 0, 0x80);
    if (((CharaPackInfo *)info)->costume != -1) {
        sprintf(name, s_pack_chara_pack_s_1d, ((CharaPackInfo *)info)->secondaryId[g_CharaNames], ((CharaPackInfo *)info)->costume);
        if (((CharaPackInfo *)info)->secondaryId == 0 || ((CharaPackInfo *)info)->secondaryId == 1) {
            if (((CharaPackInfo *)info)->variant != 1)
                sprintf(extra, s_pack_chara_pack_s_1d_1d, ((CharaPackInfo *)info)->secondaryId[g_CharaNames],
                    ((CharaPackInfo *)info)->costume, ((CharaPackInfo *)info)->variant);
        }
    } else if (((CharaPackInfo *)info)->secondaryId == 0x2A) {
        sprintf(name, s_pack_chara_pack_ner_2);
    } else if (((CharaPackInfo *)info)->secondaryId == CHARA_ARCHER_2) {
        sprintf(name, s_pack_chara_pack_emi_2);
    } else if (((CharaPackInfo *)info)->secondaryId == CHARA_ARCHER_3) {
        sprintf(name, s_pack_chara_pack_emi_3);
    } else if (((CharaPackInfo *)info)->secondaryId == CHARA_CASTER_2) {
        sprintf(name, s_pack_chara_pack_tam_2);
    } else if (((CharaPackInfo *)info)->secondaryId == CHARA_CASTER_3) {
        sprintf(name, s_pack_chara_pack_tam_3);
    } else if (((CharaPackInfo *)info)->secondaryId == 0xA) {
        sprintf(name, s_pack_chara_pack_rin_2);
    } else if (((CharaPackInfo *)info)->secondaryId == CHARA_GILGAMESH_2) {
        sprintf(name, s_pack_chara_pack_gil_2);
    } else if (((CharaPackInfo *)info)->secondaryId == CHARA_GAWAIN_2) {
        sprintf(name, s_pack_chara_pack_gaw_2);
    } else if (((CharaPackInfo *)info)->secondaryId == CHARA_ROBIN_2) {
        sprintf(name, s_pack_chara_pack_rob_2);
    } else if (((CharaPackInfo *)info)->secondaryId == CHARA_ROBIN) {
        if (((CharaPackInfo *)info)->variant != 1)
            sprintf(
                name, s_pack_chara_pack_s_d, ((CharaPackInfo *)info)->secondaryId[g_CharaNames], ((CharaPackInfo *)info)->variant);
        else
            sprintf(name, s_pack_chara_pack_s, ((CharaPackInfo *)info)->secondaryId[g_CharaNames]);
    } else {
        if (((CharaPackInfo *)info)->variant != 1)
            sprintf(
                name, s_pack_chara_pack_s_d_2, ((CharaPackInfo *)info)->secondaryId[g_CharaNames], ((CharaPackInfo *)info)->variant);
        else
            sprintf(name, s_pack_chara_pack_s, ((CharaPackInfo *)info)->secondaryId[g_CharaNames]);
    }
    if (((CharaPackInfo *)info)->secondaryId == 1 || ((CharaPackInfo *)info)->secondaryId == 0 ||
        ((CharaPackInfo *)info)->secondaryId == CHARA_SABER || ((CharaPackInfo *)info)->secondaryId == CHARA_ARCHER ||
        ((CharaPackInfo *)info)->secondaryId == CHARA_CASTER || ((CharaPackInfo *)info)->secondaryId == CHARA_GILGAMESH)
        Pak_Request(name, 0, -1, 0, 0);
    else if (((CharaPackInfo *)info)->async)
        Pak_Request(name, 4, -1, 0, 0);
    else
        Pak_Request(name, 0, -1, 0, 0);
    if (strlen(extra) != 0)
        Pak_Request(extra, 0, -1, 0, 0);
}
