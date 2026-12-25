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
extern int __vec_new(int, int, int, void *);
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

int CharaPack_IsRequestComplete(CharaPackInfo *charaPackInfo)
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

void CharaPack_Release(CharaPackView *e)
{
    char name[0x100];
    char extra[0x80];
    memset(name, 0, 0xFF);
    memset(extra, 0, 0x80);
    if (e->id != -1) {
        sprintf(name, s_pack_chara_pack_s_1d_pak, e->kind[g_CharaNames], e->id);
        if (e->kind == 0 || e->kind == 1) {
            if (e->sub != 1)
                sprintf(extra, s_pack_chara_pack_s_1d_1d_pak, e->kind[g_CharaNames], e->id, e->sub);
        }
    } else if (e->kind == CHARA_ROBIN) {
        if (e->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak, e->kind[g_CharaNames], e->sub);
        else
            sprintf(name, s_pack_chara_pack_s_pak, e->kind[g_CharaNames]);
    } else if (e->kind == 0x2A) {
        sprintf(name, s_pack_chara_pack_ner_2_pak);
    } else if (e->kind == CHARA_ARCHER_2) {
        sprintf(name, s_pack_chara_pack_emi_2_pak);
    } else if (e->kind == CHARA_ARCHER_3) {
        sprintf(name, s_pack_chara_pack_emi_3_pak);
    } else if (e->kind == CHARA_CASTER_2) {
        sprintf(name, s_pack_chara_pack_tam_2_pak);
    } else if (e->kind == CHARA_CASTER_3) {
        sprintf(name, s_pack_chara_pack_tam_3_pak);
    } else if (e->kind == 0xA) {
        sprintf(name, s_pack_chara_pack_rin_2_pak);
    } else if (e->kind == CHARA_GILGAMESH_2) {
        sprintf(name, s_pack_chara_pack_gil_2_pak);
    } else if (e->kind == CHARA_GAWAIN_2) {
        sprintf(name, s_pack_chara_pack_gaw_2_pak);
    } else if (e->kind == CHARA_ROBIN_2) {
        sprintf(name, s_pack_chara_pack_rob_2_pak);
    } else {
        if (e->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak_2, e->kind[g_CharaNames], e->sub);
        else
            sprintf(name, s_pack_chara_pack_s_pak, e->kind[g_CharaNames]);
    }
    if (!e->busy) {
        Pak_ReleaseByName((int)name);
        Pak_Release((int)name);
        if (strlen(extra) != 0) {
            Pak_ReleaseByName((int)extra);
            Pak_Release((int)extra);
        }
    }
}

struct Entry {
    char pad00[0x7C];
    int kind;
    char pad80[8];
    int id, sub;
    char pad90[0x1E];
    unsigned char busy;
};

void CharaPack_Release2(CharaPackEntry *charaPackEntry)
{
    char name[0x100];
    char extra[0x80];
    memset(name, 0, 0xFF);
    memset(extra, 0, 0x80);
    if (((Entry *)charaPackEntry)->id != -1) {
        sprintf(name, s_pack_chara_pack_s_1d_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames],
            ((Entry *)charaPackEntry)->id);
        if (((Entry *)charaPackEntry)->kind == 0 || ((Entry *)charaPackEntry)->kind == 1) {
            if (((Entry *)charaPackEntry)->sub != 1)
                sprintf(extra, s_pack_chara_pack_s_1d_1d_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames],
                    ((Entry *)charaPackEntry)->id, ((Entry *)charaPackEntry)->sub);
        }
    } else if (((Entry *)charaPackEntry)->kind == CHARA_ROBIN) {
        if (((Entry *)charaPackEntry)->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames],
                ((Entry *)charaPackEntry)->sub);
        else
            sprintf(name, s_pack_chara_pack_s_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames]);
    } else if (((Entry *)charaPackEntry)->kind == 0x2A) {
        sprintf(name, s_pack_chara_pack_ner_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_ARCHER_2) {
        sprintf(name, s_pack_chara_pack_emi_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_ARCHER_3) {
        sprintf(name, s_pack_chara_pack_emi_3_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_CASTER_2) {
        sprintf(name, s_pack_chara_pack_tam_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_CASTER_3) {
        sprintf(name, s_pack_chara_pack_tam_3_pak);
    } else if (((Entry *)charaPackEntry)->kind == 0xA) {
        sprintf(name, s_pack_chara_pack_rin_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_GILGAMESH_2) {
        sprintf(name, s_pack_chara_pack_gil_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_GAWAIN_2) {
        sprintf(name, s_pack_chara_pack_gaw_2_pak);
    } else if (((Entry *)charaPackEntry)->kind == CHARA_ROBIN_2) {
        sprintf(name, s_pack_chara_pack_rob_2_pak);
    } else {
        if (((Entry *)charaPackEntry)->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak_2, ((Entry *)charaPackEntry)->kind[g_CharaNames],
                ((Entry *)charaPackEntry)->sub);
        else
            sprintf(name, s_pack_chara_pack_s_pak, ((Entry *)charaPackEntry)->kind[g_CharaNames]);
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

int CharaPack_CreateEntries(void)
{
    int result = __vec_new(0, 0x32, 0xC0, (&CharaPackEntry_Ctor));
    g_CharaPackEntries = (CharaPackEntry *)result;
    return result;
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

struct SpawnE {
    int used;
    char p[0xBC];
};

void CharaPack_Spawn(int a, int b, int character, int kind, int f, int g, unsigned char h, int i, int j, int k,
    int variant, int m, int spawn, unsigned char o, unsigned char p, unsigned char immediate, unsigned char skipPack,
    unsigned char s, unsigned char t)
{
    for (int x = 0; x < 50; x++) {
        SpawnE *e = (SpawnE *)&g_CharaPackEntries[x];
        if (e->used == 0) {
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

struct SetBattleEnemyIdEntry {
    int used;
    char p4[0x74];
    int id;
    int kind;
    char p80[28];
    int value;
    char q[32];
};

void CharaPack_SetBattleEnemyId(int id, int value)
{
    SetBattleEnemyIdEntry *entry = 0;
    int i = 0;
    SetBattleEnemyIdEntry *cursor = (SetBattleEnemyIdEntry *)(g_CharaPackEntries + i);
    do {
        entry = cursor;
        if (entry->used && entry->id == id) {
            entry->value = value;
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}

struct SetScriptMarkerEntry {
    int used;
    char p4[0x74];
    int id;
    int kind;
    char p80[32];
    int value;
    char q[28];
};

void CharaPack_SetScriptMarker(int id, int value)
{
    SetScriptMarkerEntry *entry = 0;
    int i = 0;
    SetScriptMarkerEntry *cursor = (SetScriptMarkerEntry *)(g_CharaPackEntries + i);
    do {
        entry = cursor;
        if (entry->used && entry->id == id) {
            entry->value = value;
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
}

struct GetAltDataEntry {
    int used;
    char p4[0x74];
    int id;
    int kind;
    char p80[46];
    unsigned char flag;
    char q[17];
};

unsigned char CharaPack_GetAltData(int id)
{
    unsigned char result = 0;
    GetAltDataEntry *entry = 0;
    int i = 0;
    GetAltDataEntry *cursor = (GetAltDataEntry *)(g_CharaPackEntries + i);
    do {
        entry = cursor;
        if (entry->used && entry->kind == id) {
            result = entry->flag;
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
    return result;
}

struct RequestNewEntry {
    int used;
    void *obj;
    char p8[0x70];
    int id;
    int kind;
    char p80[0x1C];
    int value;
    int state;
    char pA4[0xA];
    unsigned char ready;
    char pAF[0x11];
};

void CharaPack_RequestNew(const char *name, int a)
{
    for (int i = 0; i < 50; i++) {
        RequestNewEntry *e = (RequestNewEntry *)&g_CharaPackEntries[i];
        if (!e->used) {
            e->used = 1;
            CharaPack_RequestByName((int)e, (int)name, a);
            do {
            } while (0);
            return;
        }
    }
}

struct SaveTransformByIdEntry {
    int used;
    char p4[0x74];
    int id;
    int kind;
    char p80[28];
    int value;
    char q[32];
};

void CharaPack_SaveTransformById(int id)
{
    SaveTransformByIdEntry *entry = 0;
    int i = 0;
    SaveTransformByIdEntry *cursor = (SaveTransformByIdEntry *)(g_CharaPackEntries + i);
    do {
        entry = cursor;
        if (entry->used && entry->id == id) {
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

struct RequestEntry {
    char pad00[0x7C];
    int kind;
    char pad80[8];
    int id, sub;
    char pad90[0x21];
    unsigned char async;
};

void CharaPack_Request(CharaPackInfo *charaPackInfo)
{
    char name[0x100];
    char extra[0x80];
    memset(name, 0, 0xFF);
    memset(extra, 0, 0x80);
    if (((RequestEntry *)charaPackInfo)->id != -1) {
        sprintf(name, s_pack_chara_pack_s_1d, ((RequestEntry *)charaPackInfo)->kind[g_CharaNames],
            ((RequestEntry *)charaPackInfo)->id);
        if (((RequestEntry *)charaPackInfo)->kind == 0 || ((RequestEntry *)charaPackInfo)->kind == 1) {
            if (((RequestEntry *)charaPackInfo)->sub != 1)
                sprintf(extra, s_pack_chara_pack_s_1d_1d, ((RequestEntry *)charaPackInfo)->kind[g_CharaNames],
                    ((RequestEntry *)charaPackInfo)->id, ((RequestEntry *)charaPackInfo)->sub);
        }
    } else if (((RequestEntry *)charaPackInfo)->kind == 0x2A) {
        sprintf(name, s_pack_chara_pack_ner_2);
    } else if (((RequestEntry *)charaPackInfo)->kind == CHARA_ARCHER_2) {
        sprintf(name, s_pack_chara_pack_emi_2);
    } else if (((RequestEntry *)charaPackInfo)->kind == CHARA_ARCHER_3) {
        sprintf(name, s_pack_chara_pack_emi_3);
    } else if (((RequestEntry *)charaPackInfo)->kind == CHARA_CASTER_2) {
        sprintf(name, s_pack_chara_pack_tam_2);
    } else if (((RequestEntry *)charaPackInfo)->kind == CHARA_CASTER_3) {
        sprintf(name, s_pack_chara_pack_tam_3);
    } else if (((RequestEntry *)charaPackInfo)->kind == 0xA) {
        sprintf(name, s_pack_chara_pack_rin_2);
    } else if (((RequestEntry *)charaPackInfo)->kind == CHARA_GILGAMESH_2) {
        sprintf(name, s_pack_chara_pack_gil_2);
    } else if (((RequestEntry *)charaPackInfo)->kind == CHARA_GAWAIN_2) {
        sprintf(name, s_pack_chara_pack_gaw_2);
    } else if (((RequestEntry *)charaPackInfo)->kind == CHARA_ROBIN_2) {
        sprintf(name, s_pack_chara_pack_rob_2);
    } else if (((RequestEntry *)charaPackInfo)->kind == CHARA_ROBIN) {
        if (((RequestEntry *)charaPackInfo)->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d, ((RequestEntry *)charaPackInfo)->kind[g_CharaNames],
                ((RequestEntry *)charaPackInfo)->sub);
        else
            sprintf(name, s_pack_chara_pack_s, ((RequestEntry *)charaPackInfo)->kind[g_CharaNames]);
    } else {
        if (((RequestEntry *)charaPackInfo)->sub != 1)
            sprintf(name, s_pack_chara_pack_s_d_2, ((RequestEntry *)charaPackInfo)->kind[g_CharaNames],
                ((RequestEntry *)charaPackInfo)->sub);
        else
            sprintf(name, s_pack_chara_pack_s, ((RequestEntry *)charaPackInfo)->kind[g_CharaNames]);
    }
    if (((RequestEntry *)charaPackInfo)->kind == 1 || ((RequestEntry *)charaPackInfo)->kind == 0 ||
        ((RequestEntry *)charaPackInfo)->kind == CHARA_SABER || ((RequestEntry *)charaPackInfo)->kind == CHARA_ARCHER ||
        ((RequestEntry *)charaPackInfo)->kind == CHARA_CASTER ||
        ((RequestEntry *)charaPackInfo)->kind == CHARA_GILGAMESH)
        Pak_Request(name, 0, -1, 0, 0);
    else if (((RequestEntry *)charaPackInfo)->async)
        Pak_Request(name, 4, -1, 0, 0);
    else
        Pak_Request(name, 0, -1, 0, 0);
    if (strlen(extra) != 0)
        Pak_Request(extra, 0, -1, 0, 0);
}
