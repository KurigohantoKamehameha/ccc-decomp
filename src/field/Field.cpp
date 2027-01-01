#include "game/ref.h"
#include "game/addr.h"
#include "game/area_funcs.h"
#include "game/battle_param.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/bg_field_globals.h"
#include "game/camera_globals.h"
#include "game/collision_data_funcs.h"
#include "game/design_data_funcs.h"
#include "game/dungeon_next_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/field_directory.h"
#include "game/field_directory_funcs.h"
#include "game/field_file.h"
#include "game/field_funcs.h"
#include "game/field_globals.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/field_scene.h"
#include "game/field_scene_funcs.h"
#include "game/field_scene_globals.h"
#include "game/file_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/game_flow_funcs.h"
#include "game/game_state_funcs.h"
#include "game/level_globals.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/named_id.h"
#include "game/new_size.h"
#include "game/objective_timer_funcs.h"
#include "game/objective_timer_globals.h"
#include "game/pak_funcs.h"
#include "game/path_funcs.h"
#include "game/save.h"
#include "game/screen_fx_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_flags.h"
#include "game/story_vars.h"
#include "game/tex_bank_funcs.h"
#include "game/var_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"
#include "game/game_camera.h"
#include "game/game_flags.h"
#include "game/field_obj.h"
#include "game/chara_ids.h"

extern "C" {
extern REF(const char) D_08A2B584[0x1A];
}

void Field_ResetSceneFlags(void)
{
    int current;
    int flag;
    GameState_SetAiValue(-1);
    flag = 0x707;
    current = 0x707;
    do {
        current = flag;
        Flag_Set(current, 0);
        flag += 1;
    } while (flag < 0x747);
}

int Field_RequestLevelPak(int areaId)
{
    BgField *bgField;
    int level;
    if (Area_IsDungeon(areaId) != 0 || Area_UsesDungeonPaks(areaId) != 0) {
        bgField = (BgField *)BgField_Get();
        if (bgField != 0) {
            bgField->fieldLevel = -1;
            if (bgField->dungeonLevel == Area_GetChapter(areaId))
                return 0;
            level = Area_GetChapter(areaId);
            if (level == -1)
                return 0;
            bgField->dungeonLevel = level;
            memset(g_LevelPakName, 0, 0x40);
            sprintf(g_LevelPakName, "pack/dungeon_level_%02d", level);
            Pak_Request(g_LevelPakName, 0, -1, 0, 0);
        }
    } else {
        bgField = (BgField *)BgField_Get();
        if (bgField != 0) {
            bgField->dungeonLevel = -1;
            if (bgField->fieldLevel == Area_GetPakKind(areaId))
                return 0;
            level = Area_GetPakKind(areaId);
            bgField->fieldLevel = level;
            if (level == -1)
                return 0;
            memset(g_LevelPakName, 0, 0x40);
            sprintf(g_LevelPakName, "pack/school_area_%02d", level);
            Pak_Request(g_LevelPakName, 0, -1, 0, 0);
        }
    }
    {
        int result = 1;
        g_LevelRequested = result;
        return result;
    }
}

int Field_IsLevelPakReady(void)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void Field_ReleaseLevelPak(void)
{
    char path[0x100];
    memset(path, 0, 0xFF);
    sprintf(path, "%s.pak", g_LevelPakName);
    Pak_ReleaseByName((Addr)path);
    Pak_Release((Addr)(path));
}

void Field_ReleaseLevelIfChanged(void)
{
    int areaId = ((FieldScene *)Field_Get())->areaId;
    struct BgField *bgField = (BgField *)BgField_Get();
    int id = areaId;
    if (Area_IsDungeon(areaId) || Area_UsesDungeonPaks(id)) {
        if (bgField) {
            int level = bgField->dungeonLevel;
            if (level == -1) {
                Field_ReleaseLevelData();
                Field_ReleaseLevelPak();
            } else if (level != Area_GetChapter(id)) {
                Field_ReleaseLevelData();
                Field_ReleaseLevelPak();
            }
        }
    } else {
        bgField = (BgField *)BgField_Get();
        if (bgField) {
            int level = bgField->fieldLevel;
            if (level == -1) {
                Field_ReleaseLevelData();
                Field_ReleaseLevelPak();
            } else if (level != Area_GetPakKind(areaId)) {
                Field_ReleaseLevelData();
                Field_ReleaseLevelPak();
            }
        }
    }
}

void Field_ReleaseLevelData(void)
{
    // Original bug: neither count goes back to 0, so the next level adds to the old numbers.
    if (g_LevelSoundBanks.count > 0 && g_LevelSoundBanks.items) {
        int i;
        for (i = 0; i < g_LevelSoundBanks.count; i++) {
            if (g_LevelSoundBanks.items[i]) {
                if (*(int *)g_LevelSoundBanks.items[i] >= 0) {
                    Sound_FreeBank((Sound *)g_Sound, *(int *)g_LevelSoundBanks.items[i]);
                }
                if (g_LevelSoundBanks.items[i]) {
                    Mem_Free(g_LevelSoundBanks.items[i]);
                    g_LevelSoundBanks.items[i] = 0;
                }
                g_LevelSoundBanks.items[i] = 0;
            }
        }
        if (g_LevelSoundBanks.items) {
            Mem_FreeHeap3(g_LevelSoundBanks.items);
            g_LevelSoundBanks.items = 0;
        }
        g_LevelSoundBanks.items = 0;
    }
    if (g_LevelEffects.count > 0 && g_LevelEffects.data) {
        int i;
        for (i = 0; i < g_LevelEffects.count; i++) {
            if (g_LevelEffects.data[i]) {
                if (g_LevelEffects.data[i]->pack) {
                    EffectSystem_RemovePack((Addr)g_LevelEffects.data[i]->pack);
                    File_Free(g_LevelEffects.data[i]->pack);
                    g_LevelEffects.data[i]->pack = 0;
                }
                if (g_LevelEffects.data[i]) {
                    Mem_Free(g_LevelEffects.data[i]);
                    g_LevelEffects.data[i] = 0;
                }
                g_LevelEffects.data[i] = 0;
            }
        }
        if (g_LevelEffects.data) {
            Mem_FreeHeap3(g_LevelEffects.data);
            g_LevelEffects.data = 0;
        }
        g_LevelEffects.data = 0;
    }
    if (g_LevelFile) {
        File_Free(g_LevelFile);
        g_LevelFile = 0;
    }
    g_LevelRequested = 0;
}

void Field_ReleaseLevel(void)
{
    Field_ReleaseLevelData();
    Field_ReleaseLevelPak();
}

struct FieldPackInit : FieldPack {
    FieldPackInit()
    {
        id = -1;
        pack = 0;
    }
};

GLOBAL_INLINE void *operator new(NewSize size)
{
    return Mem_New(size);
}

GLOBAL_INLINE void *operator new[](NewSize size)
{
    return Mem_NewArray(size);
}

void Field_LoadLevelData(void)
{
    char buf[0x100];
    BgField *bg = (BgField *)BgField_Get();
    if (!bg)
        return;
    int lvl = ((FieldScene *)Field_Get())->areaId;
    int isSub = 0;
    int id;
    if (Area_IsDungeon(lvl) || Area_UsesDungeonPaks(lvl)) {
        id = bg->dungeonLevel;
        isSub = 1;
    } else {
        id = bg->fieldLevel;
    }
    if (id == -1)
        return;
    memset(buf, 0, 0xFF);
    if (isSub) {
        sprintf(buf, "field_new/cmn/dungeon_level_%02d.bin", id);
    } else {
        sprintf(buf, "field_new/cmn/school_area_%02d.bin", id);
    }
    g_LevelFile = (FieldFileList *)File_Load(buf, 0, 0, -1, 0, 0);
    if (!g_LevelFile)
        return;
    FieldFileEntry *entries = g_LevelFile->entries;
    FieldFileEntry *entry = entries;
    for (int i = 0; i < g_LevelFile->count; i++, entry++) {
        if (!entry)
            continue;
        switch (entry->type) {
        // Original bug: the sound banks are counted, but the loop below never loads them.
        case 2:
            g_LevelSoundBanks.count++;
            break;
        case 0:
            g_LevelEffects.count++;
            break;
        }
    }
    entry = entries;
    if (g_LevelSoundBanks.count > 0) {
        g_LevelSoundBanks.items = new REF(SoundBankRef)[g_LevelSoundBanks.count];
        memset(g_LevelSoundBanks.items, 0, g_LevelSoundBanks.count * 4);
    }
    if (g_LevelEffects.count > 0) {
        g_LevelEffects.data = new REF(FieldPack)[g_LevelEffects.count];
        memset(g_LevelEffects.data, 0, g_LevelEffects.count * 4);
    }
    int idx = 0;
    for (int i = 0; i < g_LevelFile->count; i++, entry++) {
        if (!entry)
            continue;
        switch (entry->type) {
        case 0:
            g_LevelEffects.data[idx] = new FieldPackInit;
            g_LevelEffects.data[idx]->pack = File_Load(entry->name, 0, 0, -1, 0, 0);
            EffectSystem_AddPack((Addr)g_LevelEffects.data[idx]->pack, 1, 0);
            idx++;
            break;
        case 1:
            break;
        }
    }
}

int Field_LoadTexture(int id, Addr name)
{
    int result = TexBank_Load((char *)name, id, 0);
    return result;
}

int Field_LoadLists(void)
{
    Addr dirList = (Addr)File_Load((const char *)("field_new/FieldLoadList.bin"), 0, 0, -1, 0, 0);
    g_FieldDirList = dirList;
    Addr fileList = (Addr)File_Load((const char *)("field_new/FieldLoadListTable.bin"), 0, 0, -1, 0, 0);
    g_FieldFileList = (FieldFileList *)fileList;
    return 0x1;
}

void Field_ReleaseLists(void)
{
    if (!(g_FieldFileList == 0)) {
        File_Free((void *)g_FieldFileList);
        g_FieldFileList = 0;
    }
    if (!(g_FieldDirList == 0)) {
        File_Free((void *)AS_POINTER(g_FieldDirList));
        g_FieldDirList = 0;
    }
}

void Field_RequestMapPak(void *t, int areaId)
{
    char path[0x100];
    sprintf(path, "pack/field_map_%03d", areaId);
    Pak_Request(path, 0, -1, 0, 0);
}

void Field_ReleaseMapPak(void *bgFieldArg)
{
    FieldMapPack *bgField = (FieldMapPack *)bgFieldArg;
    char path[0x100];
    struct FieldDirectory info;
    char subPath[0x80];
    sprintf(path, "pack/field_map_%03d.pak", g_GameState.area);
    Pak_ReleaseByName((Addr)path);
    Pak_Release((Addr)path);
    FieldDirectory_Ctor(&info);
    if (FieldDirectory_Find(g_GameState.area, &info) && info.nameCount > 0 && strlen(bgField->pak)) {
        sprintf(subPath, "%s.pak", bgField->pak);
        Pak_ReleaseByName((Addr)subPath);
        Pak_Release((Addr)subPath);
        memset(bgField->pak, 0, 0x40);
    }
    FieldDirectory_Dtor(&info, 2);
}

unsigned char Field_IsServantName(void *bgFieldArg)
{
    FieldMapPack *bgField = (FieldMapPack *)bgFieldArg;
    char *name = bgField->pak;
    int result;
    if (strlen(name) == 0)
        return 0;
    result = 0;
    if (strstr(name, "ner") != 0 || strstr(name, "gil") != 0 || strstr(name, "tam") != 0 || strstr(name, "emi") != 0)
        result = 1;
    return result;
}

typedef struct Slot {
    REF(FieldObj) owner;
    REF(void) data;
    REF(void) collision;
} Slot;

void Field_LoadFld(BgField *bgField, FieldObj *fieldObj, int modelId)
{
    REF(const char) table[0x1A];
    char buf0[0x100];
    char buf1[0x100];
    char buf2[0x100];
    Mat44A matrix;
    Vec4A pos;
    const char *name;
    char *match;
    int index;
    if (!fieldObj) {
        return;
    }
    memcpy(table, D_08A2B584, sizeof(table));
    name = (const char *)DesignData_GetModel((DesignData *)bgField->design, modelId);
    for (int i = 0; i < 0x1A; i++) {
        match = strstr(name, table[i]);
        if (match) {
            goto found;
        }
    }
    return;
found:
    index = -1;
    sprintf(buf1, "field_new/%03d/", g_GameState.area);
    Path_StripExt(match, buf2);
    sprintf(buf0, "%s%s.fld", buf1, buf2);
    for (int i = 0; i < bgField->modelCount; i++) {
        if (!((Slot *)bgField->partCollisions)[i].data) {
            ((Slot *)bgField->partCollisions)[i].data = CollisionData_Load(buf0, 0);
            fieldObj->collisionData = ((Slot *)bgField->partCollisions)[i].data;
            ((Slot *)bgField->partCollisions)[i].owner = fieldObj;
            index = i;
            break;
        }
    }
    if (index < 0 || index >= bgField->modelCount) {
        return;
    }
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotY(&matrix, &matrix, fieldObj->rotation.y);
    pos.x = fieldObj->position.x;
    pos.y = fieldObj->position.y;
    pos.z = fieldObj->position.z;
    pos.w = 1.0f;
    Vfpu_Mat4Translate(&matrix, &matrix, &pos);
    if (fieldObj->collisionData) {
        fieldObj->collision = (Collision *)FieldAsset_AddCollision((Addr)fieldObj->collisionData, 0, &matrix);
        ((Slot *)bgField->partCollisions)[index].collision =
            (void *)FieldAsset_AddCollision((Addr)fieldObj->collisionData, 0, &matrix);
        fieldObj->vars[5] = (Model *)((Slot *)bgField->partCollisions)[index].collision;
    }
}

void Field_MakeSubMapPakName(FieldMapPack *fieldMapPack, int areaId, char *out, int a, int costume)
{
    FieldDirectory dir;
    int servantId;
    int chosen;
    FieldDirectory_Ctor(&dir);
    FieldDirectory_Find(areaId, &dir);
    servantId = g_Save.chosenServantId;
    chosen = costume;
    if (costume < 0)
        chosen = g_Save.chosenServantCostume;
    if (dir.hasServantVariant) {
        if (servantId == CHARA_SABER)
            sprintf(out, "pack/field_map_sub_%03d_ner_%d.pak", areaId, chosen);
        else if (servantId == CHARA_ARCHER)
            sprintf(out, "pack/field_map_sub_%03d_emi_%d.pak", areaId, chosen);
        else if (servantId == CHARA_CASTER)
            sprintf(out, "pack/field_map_sub_%03d_tam_%d.pak", areaId, chosen);
        else
            sprintf(out, "pack/field_map_sub_%03d_gil_%d.pak", areaId, chosen);
    } else if (dir.hasSakuraVariant) {
        sprintf(out, "pack/field_map_sub_%03d_sak_%d.pak", areaId, Var_Get(VAR_SAKURA_COSTUME));
    } else {
        sprintf(out, "pack/field_map_sub_%03d.pak", areaId);
    }
    FieldDirectory_Dtor(&dir, 2);
}

int Field_IsMapPakReady(void)
{
    Addr bgField;
    int ready;

    bgField = BgField_Get();
    ready = 0;
    if (bgField != 0) {
        ready = BgField_IsMapPakReady(bgField);
    }
    return ready;
}

void Field_RequestSubMapPak(int areaId, int p1, int p2)
{
    Addr bgField = BgField_Get();
    if (bgField == 0) {
        return;
    }
    BgField_RequestSubMapPak((FieldMapPack *)bgField, areaId, p1, p2);
}

void Field_ReleaseSubMapPak(void)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_ReleaseSubMapPak((FieldMapPack *)bgField);
}

int Field_IsSubMapPakReady(void)
{
    Addr bgField;
    int ready;

    bgField = BgField_Get();
    ready = 0;
    if (bgField != 0) {
        ready = BgField_IsSubMapPakReady(bgField);
    }
    return ready;
}

void Field_LoadMapTextures(int areaId)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_LoadTextures((Addr)bgField, areaId);
}

void Field_ReleaseMapResources(void)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_ReleaseResources((int *)bgField);
}

int Field_LoadParamList(void)
{
    Addr table = (Addr)File_Load((const char *)("field_new/FieldParamList.bin"), 0, 0, -1, 0, 0);
    g_FieldParamTable = table;
    return 0x1;
}

void Field_ReleaseParamList(void)
{
    if (g_FieldParamTable == 0) {
        return;
    }
    File_Free((void *)AS_POINTER(g_FieldParamTable));
    g_FieldParamTable = 0;
}

typedef struct FieldView {
    int id;
    int data[30];
} FieldView;

typedef struct Table {
    int count;
    int pad[3];
} Table;

int Field_FindParam(int id, FieldView *out)
{
    Table *table;
    int y40;
    FieldView *field;
    if (!(*(REF(Table) *)&g_FieldParamTable)) {
        return 0;
    }
    int i, count, found;
    table = (*(REF(Table) *)&g_FieldParamTable);
    found = 0;
    count = (*(REF(Table) *)&g_FieldParamTable)->count;
    field = (FieldView *)(1 + table);
    for (i = 0; i < count; i++, field++) {
        if (field->id == id) {
            *((FieldView *)out) = *field;
            y40 = 1;
            found = y40;
            break;
        }
    }
    return found;
}

int Field_RequestResidentPak(int areaId)
{
    char a[256], b[256];
    int kind;
    BgField *bgField;
    if (Area_IsDungeon(areaId) != 0 || Area_UsesDungeonPaks(areaId) != 0) {
        bgField = (BgField *)BgField_Get();
        if (bgField != 0) {
            kind = BG_RESIDENT_DUNGEON;
            if (bgField->residentKind == kind)
                return 0;
            bgField->residentKind = kind;
            sprintf(a, "pack/dungeon_resident");
            Pak_Request(a, 0, -1, 0, 0);
        }
    } else {
        bgField = (BgField *)BgField_Get();
        if (bgField != 0) {
            kind = BG_RESIDENT_SCHOOL;
            if (bgField->residentKind == kind)
                return 0;
            bgField->residentKind = kind;
            sprintf(b, "pack/school_resident");
            Pak_Request(b, 0, -1, 0, 0);
        }
    }
    {
        int result = 1;
        g_ResidentRequested = result;
        return result;
    }
}

int Field_IsResidentPakReady(void)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void Field_ReleaseResidentPak(void)
{
    BgField *bgField;
    unsigned char path[256];

    bgField = (BgField *)BgField_Get();
    if (bgField != 0) {
        if (bgField->residentKind == BG_RESIDENT_DUNGEON) {
            sprintf((char *)path, "pack/dungeon_resident.pak");
        } else {
            sprintf((char *)path, "pack/school_resident.pak");
        }
        Pak_ReleaseByName((Addr)path);
        Pak_Release((Addr)path);
    }
}

void Field_ReleaseResidentIfChanged(void)
{
    BgField *bgField;
    int areaId;

    areaId = ((FieldScene *)Field_Get())->areaId;
    bgField = (BgField *)BgField_Get();
    if ((Area_IsDungeon(areaId) != 0) || (Area_UsesDungeonPaks(areaId) != 0)) {
        if ((bgField != 0) && (bgField->residentKind != BG_RESIDENT_DUNGEON)) {
            Field_ReleaseResidentData();
            Field_ReleaseResidentPak();
        }
    } else if ((bgField != 0) && (bgField->residentKind == BG_RESIDENT_DUNGEON)) {
        Field_ReleaseResidentData();
        Field_ReleaseResidentPak();
    }
}

void Field_ReleaseResidentData(void)
{
    // Same mistake as in Field_ReleaseLevelData.
    if (g_ResidentSoundBanks.count > 0 && g_ResidentSoundBanks.items) {
        int i;
        for (i = 0; i < g_ResidentSoundBanks.count; i++) {
            if (g_ResidentSoundBanks.items[i]) {
                if (*(int *)g_ResidentSoundBanks.items[i] >= 0) {
                    Sound_FreeBank((Sound *)g_Sound, *(int *)g_ResidentSoundBanks.items[i]);
                }
                if (g_ResidentSoundBanks.items[i]) {
                    Mem_Free(g_ResidentSoundBanks.items[i]);
                    g_ResidentSoundBanks.items[i] = 0;
                }
                g_ResidentSoundBanks.items[i] = 0;
            }
        }
        if (g_ResidentSoundBanks.items) {
            Mem_FreeHeap3(g_ResidentSoundBanks.items);
            g_ResidentSoundBanks.items = 0;
        }
        g_ResidentSoundBanks.items = 0;
    }
    if (g_ResidentEffects.count > 0 && g_ResidentEffects.data) {
        int i;
        for (i = 0; i < g_ResidentEffects.count; i++) {
            if (g_ResidentEffects.data[i]) {
                if (g_ResidentEffects.data[i]->pack) {
                    EffectSystem_RemovePack((Addr)g_ResidentEffects.data[i]->pack);
                    File_Free(g_ResidentEffects.data[i]->pack);
                    g_ResidentEffects.data[i]->pack = 0;
                }
                if (g_ResidentEffects.data[i]) {
                    Mem_Free(g_ResidentEffects.data[i]);
                    g_ResidentEffects.data[i] = 0;
                }
                g_ResidentEffects.data[i] = 0;
            }
        }
        if (g_ResidentEffects.data) {
            Mem_FreeHeap3(g_ResidentEffects.data);
            g_ResidentEffects.data = 0;
        }
        g_ResidentEffects.data = 0;
    }
    if (g_ResidentFile) {
        File_Free(g_ResidentFile);
        g_ResidentFile = 0;
    }
    g_ResidentRequested = 0;
}

void Field_ReleaseResident(void)
{
    Field_ReleaseResidentData();
    Field_ReleaseResidentPak();
}

struct ResidentSoundBank : SoundBankRef {
    ResidentSoundBank() { id = -1; }

    inline void Load(int);
};

inline void ResidentSoundBank::Load(int bankId)
{
    Sound_LoadBank(g_Sound, bankId);
    id = bankId;
}

inline int FindBank(const char *name)
{
    NamedId table[2];
    table[0].name = "sound/se/zako";
    table[0].id = 0x3E;
    table[1].name = "sound/se/es_school";
    table[1].id = 5;
    int id = -1;
    for (unsigned int i = 0; i < 2; i++) {
        if (!strcmp(table[i].name, name)) {
            id = table[i].id;
            break;
        }
    }
    return id;
}

void Field_LoadResident(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return;
    char path[0x100];
    int kind = bgField->residentKind;
    memset(path, 0, 0xFF);
    if (kind == BG_RESIDENT_DUNGEON) {
        sprintf(path, "field_new/cmn/dungeon_resident.bin");
    } else {
        sprintf(path, "field_new/cmn/school_resident.bin");
    }
    g_ResidentFile = (FieldFileList *)File_Load(path, 0, 0, -1, 0, 0);
    if (!g_ResidentFile)
        return;
    FieldFileEntry *entries = g_ResidentFile->entries;
    FieldFileEntry *entry = entries;
    for (int i = 0; i < g_ResidentFile->count; i++, entry++) {
        if (!entry)
            continue;
        switch (entry->type) {
        case 2:
            g_ResidentSoundBanks.count++;
            break;
        case 0:
            g_ResidentEffects.count++;
            break;
        }
    }
    entry = entries;
    if (g_ResidentSoundBanks.count > 0) {
        g_ResidentSoundBanks.items = new REF(SoundBankRef)[g_ResidentSoundBanks.count];
        memset(g_ResidentSoundBanks.items, 0, g_ResidentSoundBanks.count * 4);
    }
    if (g_ResidentEffects.count > 0) {
        g_ResidentEffects.data = new REF(FieldPack)[g_ResidentEffects.count];
        memset(g_ResidentEffects.data, 0, g_ResidentEffects.count * 4);
    }
    int effectIndex = 0, soundIndex = 0;
    for (int i = 0; i < g_ResidentFile->count; i++, entry++) {
        if (!entry)
            continue;
        switch (entry->type) {
        case 2: {
            ResidentSoundBank *sound = new ResidentSoundBank;
            if (sound) {
                sound->Load(FindBank(entry->name));
                g_ResidentSoundBanks.items[soundIndex] = sound;
                soundIndex++;
            }
            break;
        }
        case 0:
            g_ResidentEffects.data[effectIndex] = new FieldPackInit;
            g_ResidentEffects.data[effectIndex]->pack = File_Load(entry->name, 0, 0, -1, 0, 0);
            EffectSystem_AddPack((Addr)g_ResidentEffects.data[effectIndex]->pack, 1, 0);
            effectIndex++;
            break;
        }
    }
}

void Field_PlayEncounterEffectStub(void *arg0, int arg1)
{
}

Addr Field_Get(void)
{
    return (Addr)g_FieldScene;
}

void Field_SetSkipNext(unsigned char skip)
{
    g_FieldSkipNext = skip;
}

unsigned char Field_GetSkipNext(void)
{
    return g_FieldSkipNext;
}

int Field_IsActive(void)
{
    Addr scene = Field_Get();
    return (scene != 0);
}

void Field_Destroy(void)
{
    FieldScene_Destroy();
}

void Field_Unload(void)
{
    Addr scene = Field_Get();
    if (scene == 0) {
        return;
    }
    FieldScene_Unload((FieldScene *)scene);
    BgField_ReleaseMapPak();
}

void Field_Exit(void)
{
    Field_Destroy();
    if (Field_GetSkipNext()) {
        Field_SetSkipNext(0);
        return;
    }
    GameFlow_RequestNext((GameFlow *)GameFlow_Get());
}

Addr Field_GetInfo(void)
{
    FieldScene *scene;
    Addr result;

    scene = (FieldScene *)Field_Get();
    result = 0;
    if (scene != 0) {
        result = (Addr)&scene->flags;
    }
    return result;
}

void Field_SetFlag(int flag)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene == 0) {
        return;
    }
    scene->flags = (scene->flags | flag);
}

int Field_GetFlags(void)
{
    int flags;
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene != 0) {
        flags = scene->flags;
    } else {
        flags = 0x0;
    }
    return flags;
}

void Field_ClearFlag(int flag)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene == 0) {
        return;
    }
    scene->flags = (scene->flags & (~flag));
}

int Field_HasFlag(int flag)
{
    int result;
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene == 0) {
        result = 0x0;
    } else {
        result = ((scene->flags & flag) != 0);
    }
    return result;
}

void Field_SetPointTable(int table)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene != 0) {
        scene->pointTable = table;
        return;
    }
}

void Field_SetPointNames(Addr names)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene != 0) {
        scene->pointNames = (void *)names;
        return;
    }
}

Addr Field_GetPoint(int index, Addr out)
{
    Addr scene;
    Addr result;

    scene = Field_Get();
    result = 0;
    if (scene != 0) {
        result = (Addr)FieldScene_GetPoint(scene, index, (unsigned int *)out);
    }
    return result;
}

int Field_FindPoint(Addr name)
{
    Addr scene;
    int result;

    scene = Field_Get();
    result = -1;
    if (scene != 0) {
        result = FieldScene_FindPoint((FieldScene *)scene, (char *)name);
    }
    return result;
}

void Field_SetArea(int areaId)
{
    FieldScene *scene;

    if (areaId != -1) {
        scene = (FieldScene *)Field_Get();
        if (scene != 0) {
            scene->areaId = areaId;
            if ((areaId == 0x20) || (areaId == 0x21)) {
                TexBank_SetUseEdram(0);
            } else {
                TexBank_SetUseEdram(1);
            }
            scene->state = FIELD_STATE_REQUEST_RESIDENT;
        }
    }
}

void Field_SetEnabled(unsigned char enabled, int skip)
{
    Addr scene = Field_Get();
    if (scene)
        FieldScene_SetEnabled((FieldScene *)scene, enabled, skip);
}

Script *Field_GetScript(void)
{
    FieldScene *scene;
    Script *result;

    scene = (FieldScene *)Field_Get();
    result = 0;
    if (scene != 0) {
        result = &scene->script;
    }
    return result;
}

void Field_CopyScript(Script *script)
{
    Script *fieldScript;
    int taskCount;

    if (script && (fieldScript = Field_GetScript(), fieldScript != 0) && fieldScript->tasks && fieldScript->vars) {
        script->vars = fieldScript->vars;
        script->varCount = fieldScript->varCount;
        script->tasks = fieldScript->tasks;
        taskCount = fieldScript->taskCount;
        script->flags |= 0x60;
        script->taskCount = taskCount;
    }
}

void Field_RequestArea(int areaId, int entryPoint)
{
    g_GameState.flags = (g_GameState.flags | GAME_AREA_CHANGE);
    g_GameState.nextArea = areaId;
    g_GameState.entryPoint = entryPoint;
}

void Field_ChangeArea(int areaId)
{
    struct FieldScene *scene = (FieldScene *)Field_Get();
    if (!scene)
        return;
    scene->areaId = areaId;
    if (areaId == 0x20 || areaId == 0x21)
        TexBank_SetUseEdram(0);
    else
        TexBank_SetUseEdram(1);
    if (scene->fadeOutFrames > 0) {
        if (!scene->whiteFade)
            ScreenFx_StartFieldFade(0, 0xFF000000, scene->fadeOutFrames);
        else
            ScreenFx_StartFieldFade(0xFFFFFF, 0xFFFFFFFF, scene->fadeOutFrames);
        scene->state = FIELD_STATE_FADE_OUT;
    } else
        scene->state = FIELD_STATE_UNLOAD;
}

void Field_SetScriptTable(int table)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene != 0) {
        scene->scriptTable = table;
        return;
    }
}

int Field_RunScript(int scriptId)
{
    Addr scene;
    int result;

    scene = Field_Get();
    result = 0;
    if (scene != 0) {
        result = FieldScene_RunScript((FieldScene *)scene, scriptId);
    }
    return result;
}

void Field_StartBattle(Addr player, Addr enemy, int p2, int p3, float angle)
{
    Addr scene = Field_Get();
    if (scene == 0) {
        return;
    }
    if (player == 0) {
        return;
    }
    if (enemy == 0) {
        return;
    }
    FieldScene_StartBattle((FieldScene *)scene, (Actor *)player, (Actor *)enemy, p2, p3, angle);
}

BattleParam Field_GetBattleParam(void)
{
    BattleParam param;
    Addr scene = Field_Get();
    int k;
    if (scene == 0) {
        param.outcome = 0;
        param.actionCount = 0;
        param.perfectFlags = 0;
        param.battleId = -1;
        param.flags = 0;
        for (k = 0; k < 4; k++) {
            param.slotIds[k] = -1;
            param.paramIds[k] = -1;
            param.unitParams[k] = 0;
            param.f38[k] = -1;
            param.modelVariants[k] = 1;
            param.costumes[k] = -1;
            param.paramOffsets[k] = 0;
        }
        param.battleArea = 0x82;
        param.turnLimit = 0;
        return param;
    }
    return ((FieldScene *)scene)->battle;
}

void Field_SetBattleParam(BattleParam *battleParam)
{
    void *scene = (void *)Field_Get();
    if (scene)
        FieldScene_SetBattleParam((FieldScene *)scene, battleParam);
}

struct BattleResult {
    char pad0[0x8];
    int perfectFlags;
};

void Field_RecordPerfectBattle(void *paramArg)
{
    BattleResult *param = (BattleResult *)paramArg;
    if ((param->perfectFlags & 0x1) == 0) {
        return;
    }
    int progress = Var_Get(VAR_STORY_PROGRESS);
    if (progress != 0x83E) {
        return;
    }
    Flag_Set(FLAG_PERFECT_BATTLE, 0x1);
}

int Field_GetEnemyKind(void)
{
    int kind;
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene != 0) {
        kind = scene->enemyKind;
    } else {
        kind = -1;
    }
    return kind;
}

void Field_StartFadeIn(void)
{
    void *scene = (void *)Field_Get();
    if (scene)
        FieldScene_StartFadeIn((FieldScene *)scene);
}

void Field_ClearFade(void)
{
    void *scene = (void *)Field_Get();
    if (scene)
        FieldScene_ClearFade((FieldScene *)scene);
}

int Field_UpdateFade(void)
{
    Addr scene;

    scene = Field_Get();
    if (scene != 0) {
        return FieldScene_UpdateFade((FieldScene *)scene);
    }
    return 1;
}

int Field_HasNoFade(void)
{
    Addr scene;

    scene = Field_Get();
    if (scene != 0) {
        return FieldScene_HasNoFade((FieldScene *)scene);
    }
    return 1;
}

void Field_SetScriptFlag(unsigned char flag)
{
    unsigned short new_var2;
    FieldScene *scene = (FieldScene *)(Field_Get());
    unsigned char new_var;
    new_var = flag;
    if (scene) {
        new_var2 = new_var;
        scene->scriptFlag = new_var2;
    }
}

int Field_GetScriptFlag(void)
{
    int flag;
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene != 0) {
        flag = scene->scriptFlag;
    } else {
        flag = 0x0;
    }
    return flag;
}

void Field_UpdateObjectiveTimer(void)
{
    int hasFlag = Field_HasFlag(FIELD_CONTROLS_ENABLED);
    if (hasFlag == 0) {
        return;
    }
    ObjectiveTimer_Update();
}

void Field_ShowObjective(void)
{
    Addr dungeonNext;

    dungeonNext = DungeonNext_Get();
    if ((dungeonNext != 0) && (g_ObjectiveTimerState != OBJECTIVE_TIMER_SHOWN) &&
        (DungeonNext_IsShown((DungeonNext *)dungeonNext) == 0)) {
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0;
        g_ObjectiveTimerState = OBJECTIVE_TIMER_SHOWN;
        DungeonNext_Show((DungeonNext *)DungeonNext_Get());
    }
}

void Field_HideObjective(void)
{
    g_ObjectiveTimerCount = 0;
    g_ObjectiveTimerLimit = 0;
    g_ObjectiveTimerState = OBJECTIVE_TIMER_IDLE;
    DungeonNext_Hide((DungeonNext *)DungeonNext_Get());
}

void Field_ShowObjectiveBriefly(void)
{
    Addr dungeonNext;

    dungeonNext = DungeonNext_Get();
    if ((dungeonNext != 0) && (g_ObjectiveTimerState != OBJECTIVE_TIMER_START_BRIEF) &&
        (DungeonNext_IsShown((DungeonNext *)dungeonNext) == 0)) {
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0;
        g_ObjectiveTimerState = OBJECTIVE_TIMER_START_BRIEF;
        DungeonNext_Show((DungeonNext *)DungeonNext_Get());
    }
}

int Field_EscapedLastBattle(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        return param->outcome == BATTLE_ESCAPED;
    }
    return 0;
}

inline void Sub(Vec3Copy &o, const Vec3Copy &a, const Vec3Copy &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o = r;
}

inline void Scale(Vec3Copy &o, const Vec3Copy &a, float s)
{
    Vec3Copy r;
    Vfpu_Vec3Scale(&r, &a, s);
    o = r;
}

inline void Add(Vec3W &o, const Vec3Copy &a, const Vec3Copy &b)
{
    Vec3Copy r;
    Vfpu_Vec3Add(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

struct X {
    char p[0xA20];
    Vec3Copy pos;
};

void Field_PlayEncounterEffect(Actor *actor, Actor *actor2)
{
    Vec3W midpoint;
    Vec3Copy halfDelta, delta;
    Vec3W pos;
    Vec3WA scale;
    Vec3WA rot;
    int i, j;
    Sub(delta, ((X *)actor2)->pos, ((X *)actor)->pos);
    Scale(halfDelta, delta, 0.5f);
    Add(midpoint, ((X *)actor)->pos, halfDelta);
    pos = midpoint;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    if (FieldObj_FindScriptEntry(-1, "encounter", &i, &j))
        FieldObj_New(g_FieldObjLists[2], i, j, (Vec3WA *)&pos, &scale, &rot, 0, 0);
    GameCamera_StartShakeEx(g_Camera, CAMERA_SHAKE_RANDOM_NO_RETURN, 0x5A, 0.0f, 1.25f, 0.875f, 0.875f, 100.0f, 100.0f);
    Field_PlayEncounterEffectStub((X *)actor2, 0);
}
