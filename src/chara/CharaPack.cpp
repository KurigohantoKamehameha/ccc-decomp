#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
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
extern const char s_pack_chara_pack_s_1d_pak[UNSIZED], s_pack_chara_pack_s_1d_1d_pak[UNSIZED],
    s_pack_chara_pack_s_d_pak[UNSIZED], s_pack_chara_pack_s_pak[UNSIZED], s_pack_chara_pack_s_d_pak_2[UNSIZED],
    s_pack_chara_pack_ner_2_pak[UNSIZED], s_pack_chara_pack_emi_2_pak[UNSIZED], s_pack_chara_pack_emi_3_pak[UNSIZED],
    s_pack_chara_pack_tam_2_pak[UNSIZED], s_pack_chara_pack_tam_3_pak[UNSIZED], s_pack_chara_pack_rin_2_pak[UNSIZED],
    s_pack_chara_pack_gil_2_pak[UNSIZED], s_pack_chara_pack_gaw_2_pak[UNSIZED], s_pack_chara_pack_rob_2_pak[UNSIZED],
    s_pack_chara_pack_s_1d_1d[UNSIZED], s_pack_chara_pack_s_d[UNSIZED], s_pack_chara_pack_s_d_2[UNSIZED],
    s_pack_chara_pack_ner_2[UNSIZED], s_pack_chara_pack_emi_2[UNSIZED], s_pack_chara_pack_emi_3[UNSIZED],
    s_pack_chara_pack_tam_2[UNSIZED], s_pack_chara_pack_tam_3[UNSIZED], s_pack_chara_pack_rin_2[UNSIZED],
    s_pack_chara_pack_gil_2[UNSIZED], s_pack_chara_pack_gaw_2[UNSIZED], s_pack_chara_pack_rob_2[UNSIZED];
extern char s_pack_chara_pack_s_1d[UNSIZED], s_pack_chara_pack_s[UNSIZED];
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
        Pak_ReleaseByName((Addr)name);
        Pak_Release((Addr)name);
        if (strlen(extra) != 0) {
            Pak_ReleaseByName((Addr)extra);
            Pak_Release((Addr)extra);
        }
    }
}

void CharaPack_Release2(CharaPackEntry *charaPackEntry)
{
    char name[0x100];
    char extra[0x80];
    memset(name, 0, 0xFF);
    memset(extra, 0, 0x80);
    if (charaPackEntry->fields.costume != -1) {
        sprintf(name, s_pack_chara_pack_s_1d_pak, charaPackEntry->fields.secondaryId[g_CharaNames],
            charaPackEntry->fields.costume);
        if (charaPackEntry->fields.secondaryId == 0 || charaPackEntry->fields.secondaryId == 1) {
            if (charaPackEntry->fields.variant != 1)
                sprintf(extra, s_pack_chara_pack_s_1d_1d_pak, charaPackEntry->fields.secondaryId[g_CharaNames],
                    charaPackEntry->fields.costume, charaPackEntry->fields.variant);
        }
    } else if (charaPackEntry->fields.secondaryId == CHARA_ROBIN) {
        if (charaPackEntry->fields.variant != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak, charaPackEntry->fields.secondaryId[g_CharaNames],
                charaPackEntry->fields.variant);
        else
            sprintf(name, s_pack_chara_pack_s_pak, charaPackEntry->fields.secondaryId[g_CharaNames]);
    } else if (charaPackEntry->fields.secondaryId == 0x2A) {
        sprintf(name, s_pack_chara_pack_ner_2_pak);
    } else if (charaPackEntry->fields.secondaryId == CHARA_ARCHER_2) {
        sprintf(name, s_pack_chara_pack_emi_2_pak);
    } else if (charaPackEntry->fields.secondaryId == CHARA_ARCHER_3) {
        sprintf(name, s_pack_chara_pack_emi_3_pak);
    } else if (charaPackEntry->fields.secondaryId == CHARA_CASTER_2) {
        sprintf(name, s_pack_chara_pack_tam_2_pak);
    } else if (charaPackEntry->fields.secondaryId == CHARA_CASTER_3) {
        sprintf(name, s_pack_chara_pack_tam_3_pak);
    } else if (charaPackEntry->fields.secondaryId == 0xA) {
        sprintf(name, s_pack_chara_pack_rin_2_pak);
    } else if (charaPackEntry->fields.secondaryId == CHARA_GILGAMESH_2) {
        sprintf(name, s_pack_chara_pack_gil_2_pak);
    } else if (charaPackEntry->fields.secondaryId == CHARA_GAWAIN_2) {
        sprintf(name, s_pack_chara_pack_gaw_2_pak);
    } else if (charaPackEntry->fields.secondaryId == CHARA_ROBIN_2) {
        sprintf(name, s_pack_chara_pack_rob_2_pak);
    } else {
        if (charaPackEntry->fields.variant != 1)
            sprintf(name, s_pack_chara_pack_s_d_pak_2, charaPackEntry->fields.secondaryId[g_CharaNames],
                charaPackEntry->fields.variant);
        else
            sprintf(name, s_pack_chara_pack_s_pak, charaPackEntry->fields.secondaryId[g_CharaNames]);
    }
    Pak_ReleaseByName((Addr)name);
    Pak_Release((Addr)name);
    if (strlen(extra) != 0) {
        Pak_ReleaseByName((Addr)extra);
        Pak_Release((Addr)extra);
    }
}

void CharaPack_RequestByName(CharaPackInfo *info, Addr id, int variant)
{
    char path[256];
    memset(path, 0, 0xFF);
    if (variant != -1)
        sprintf(path, s_pack_chara_pack_s_1d, g_CharaNames[id], info->costume);
    else
        sprintf(path, s_pack_chara_pack_s, g_CharaNames[info->secondaryId]);
    info->secondaryId = id;
    info->fAF = 1;
    CharaPack_Request(info);
    info->state = 2;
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

void CharaPack_Spawn(int side, int slot, int character, int kind, int f, Addr g, bool h, Addr i, int j, int k,
    int variant, int m, int spawn, bool o, bool p, bool immediate, bool skipPack, bool s, bool t)
{
    for (int index = 0; index < 50; index++) {
        CharaPackEntry *entry = &g_CharaPackEntries[index];
        if (entry->fields.data == 0) {
            CharaPackEntry_Setup((CharaPackInfo *)entry, side, slot, character, kind, f, g, h, i, j, k, variant, m,
                spawn, o, p, immediate, skipPack, s, t);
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

void CharaPack_Release2ByCharaId(int id)
{
    CharaPackEntry tmp;
    int i = 0;
    CharaPackEntry *entry = (g_CharaPackEntries + i);
    do {
        CharaPackEntry *current = entry;
        if (current->fields.secondaryId == id && current->fields.data) {
            CharaPack_Release2(current);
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

void CharaPack_ReleaseByCharaId(int id)
{
    CharaPackInfo tmp;
    int i = 0;
    CharaPackInfo *entry = (CharaPackInfo *)(g_CharaPackEntries + i);
    do {
        CharaPackInfo *current = entry;
        if (current && current->secondaryId == id && current->data) {
            CharaPack_Release((CharaPackView *)current);
            CharaPackEntry_Ctor(&tmp);
            *entry = tmp;
            CharaPackEntry_Dtor(&tmp, 2);
            break;
        }
        ++i;
        ++entry;
    } while (i < 50);
}

void CharaPack_ReleaseByKind(int id)
{
    CharaPackInfo tmp;
    int i = 0;
    CharaPackInfo *entry = (CharaPackInfo *)(g_CharaPackEntries + i);
    do {
        CharaPackInfo *current = entry;
        if (current->data && current->id == id) {
            CharaPack_Release((CharaPackView *)current);
            CharaPackEntry_Ctor(&tmp);
            *entry = tmp;
            CharaPackEntry_Dtor(&tmp, 2);
            break;
        }
        ++i;
        ++entry;
    } while (i < 50);
}

void CharaPack_UnloadByCharaId(int id)
{
    int i;
    for (i = 0; i < 50; i++) {
        struct CharaPackInfo *charaPackInfo = &((CharaPackInfo *)g_CharaPackEntries)[i];
        if (charaPackInfo->data && charaPackInfo->secondaryId == id)
            CharaPack_Release((CharaPackView *)charaPackInfo);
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
    REF(void) obj;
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

void CharaPack_SetAliasById(int id, int *alias)
{
    for (int i = 0; i < 50; i++) {
        struct SetAliasByIdE *entry = (SetAliasByIdE *)&g_CharaPackEntries[i];
        if (entry->used && (entry->id == id)) {
            CharaPackEntry_SetAlias((CharaPackInfo *)entry, (const char *)alias);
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
                Actor_SetPosVec(entry->fields.obj, value);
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
                Actor_SetRotationVec(entry->fields.obj, value);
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
    CharaPackEntry *cursor = (g_CharaPackEntries + i);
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
    CharaPackEntry *cursor = (g_CharaPackEntries + i);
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

bool CharaPack_GetAltData(int id)
{
    bool result = 0;
    CharaPackEntry *entry = 0;
    int i = 0;
    CharaPackEntry *cursor = (g_CharaPackEntries + i);
    do {
        entry = cursor;
        if (entry->fields.data && entry->fields.secondaryId == id) {
            result = *(bool *)&entry->fields.immediate;
            break;
        }
        ++i;
        ++cursor;
    } while (i < 50);
    return result;
}

void CharaPack_RequestNew(const char *charaId, int variant)
{
    for (int i = 0; i < 50; i++) {
        CharaPackEntry *entry = &g_CharaPackEntries[i];
        if (!entry->fields.data) {
            entry->fields.data = (void *)1;
            CharaPack_RequestByName((CharaPackInfo *)entry, (Addr)charaId, variant);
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
    CharaPackEntry *cursor = (g_CharaPackEntries + i);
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
    if (info->costume != -1) {
        sprintf(name, s_pack_chara_pack_s_1d, info->secondaryId[g_CharaNames], info->costume);
        if (info->secondaryId == 0 || info->secondaryId == 1) {
            if (info->variant != 1)
                sprintf(
                    extra, s_pack_chara_pack_s_1d_1d, info->secondaryId[g_CharaNames], info->costume, info->variant);
        }
    } else if (info->secondaryId == 0x2A) {
        sprintf(name, s_pack_chara_pack_ner_2);
    } else if (info->secondaryId == CHARA_ARCHER_2) {
        sprintf(name, s_pack_chara_pack_emi_2);
    } else if (info->secondaryId == CHARA_ARCHER_3) {
        sprintf(name, s_pack_chara_pack_emi_3);
    } else if (info->secondaryId == CHARA_CASTER_2) {
        sprintf(name, s_pack_chara_pack_tam_2);
    } else if (info->secondaryId == CHARA_CASTER_3) {
        sprintf(name, s_pack_chara_pack_tam_3);
    } else if (info->secondaryId == 0xA) {
        sprintf(name, s_pack_chara_pack_rin_2);
    } else if (info->secondaryId == CHARA_GILGAMESH_2) {
        sprintf(name, s_pack_chara_pack_gil_2);
    } else if (info->secondaryId == CHARA_GAWAIN_2) {
        sprintf(name, s_pack_chara_pack_gaw_2);
    } else if (info->secondaryId == CHARA_ROBIN_2) {
        sprintf(name, s_pack_chara_pack_rob_2);
    } else if (info->secondaryId == CHARA_ROBIN) {
        if (info->variant != 1)
            sprintf(name, s_pack_chara_pack_s_d, info->secondaryId[g_CharaNames], info->variant);
        else
            sprintf(name, s_pack_chara_pack_s, info->secondaryId[g_CharaNames]);
    } else {
        if (info->variant != 1)
            sprintf(name, s_pack_chara_pack_s_d_2, info->secondaryId[g_CharaNames], info->variant);
        else
            sprintf(name, s_pack_chara_pack_s, info->secondaryId[g_CharaNames]);
    }
    if (info->secondaryId == 1 || info->secondaryId == 0 || info->secondaryId == CHARA_SABER ||
        info->secondaryId == CHARA_ARCHER || info->secondaryId == CHARA_CASTER || info->secondaryId == CHARA_GILGAMESH)
        Pak_Request(name, 0, -1, 0, 0);
    else if (info->async)
        Pak_Request(name, 4, -1, 0, 0);
    else
        Pak_Request(name, 0, -1, 0, 0);
    if (strlen(extra) != 0)
        Pak_Request(extra, 0, -1, 0, 0);
}
