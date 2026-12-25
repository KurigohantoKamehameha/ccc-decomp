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
#include "game/game_state_funcs.h"
#include "game/level_globals.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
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

extern "C" {
extern char D_08A1FBC0[1];
extern char D_08A1FBD8[1];
extern char D_08A1FBF0[1];
extern char D_08A1FC50[];
extern char D_08A1FC6C[];
extern char D_08A1FDF0[1];
extern char D_08A1FE04[1];
extern char D_08A1FE58[1];
extern char D_08A1FE5C[1];
extern char D_08A1FE60[1];
extern char D_08A1FE64[1];
extern const char *D_08A2B584[0x1A];
extern char D_08A1FFC8[1];
extern char D_08A1FFD8[1];
extern char D_08A1FFF8[1];
extern char D_08A2001C[1];
extern char D_08A20040[1];
extern char D_08A20064[1];
extern char D_08A20088[1];
extern char D_08A200AC[1];
extern char D_08A20200[];
extern char D_08A20220[1];
extern char D_08A20238[1];
extern char D_08A20250[1];
extern char D_08A2026C[1];
extern char D_08A21198[];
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
            memset(D_08B6CA30, 0, 0x40);
            sprintf(D_08B6CA30, D_08A1FBC0, level);
            Pak_Request(D_08B6CA30, 0, -1, 0, 0);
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
            memset(D_08B6CA30, 0, 0x40);
            sprintf(D_08B6CA30, D_08A1FBD8, level);
            Pak_Request(D_08B6CA30, 0, -1, 0, 0);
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
    sprintf(path, D_08A1FBF0, D_08B6CA30);
    Pak_ReleaseByName((int)path);
    Pak_Release((int)(path));
}

struct Arr1 {
    int count;

    struct E1 {
        int bankId;
    } **data;
};

void Field_ReleaseLevelData(void)
{
    if (((Arr1 *)&g_LevelSoundBanks)->count > 0 && ((Arr1 *)&g_LevelSoundBanks)->data) {
        int i;
        for (i = 0; i < ((Arr1 *)&g_LevelSoundBanks)->count; i++) {
            if (((Arr1 *)&g_LevelSoundBanks)->data[i]) {
                if (((Arr1 *)&g_LevelSoundBanks)->data[i]->bankId >= 0) {
                    Sound_FreeBank((Sound *)g_Sound, ((Arr1 *)&g_LevelSoundBanks)->data[i]->bankId);
                }
                if (((Arr1 *)&g_LevelSoundBanks)->data[i]) {
                    Mem_Free(((Arr1 *)&g_LevelSoundBanks)->data[i]);
                    ((Arr1 *)&g_LevelSoundBanks)->data[i] = 0;
                }
                ((Arr1 *)&g_LevelSoundBanks)->data[i] = 0;
            }
        }
        if (((Arr1 *)&g_LevelSoundBanks)->data) {
            Mem_FreeHeap3(((Arr1 *)&g_LevelSoundBanks)->data);
            ((Arr1 *)&g_LevelSoundBanks)->data = 0;
        }
        ((Arr1 *)&g_LevelSoundBanks)->data = 0;
    }
    if (g_LevelEffects.count > 0 && g_LevelEffects.data) {
        int i;
        for (i = 0; i < g_LevelEffects.count; i++) {
            if (g_LevelEffects.data[i]) {
                if (g_LevelEffects.data[i]->pack) {
                    EffectSystem_RemovePack((int)g_LevelEffects.data[i]->pack);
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
    if (((void *)g_LevelFile)) {
        File_Free(((void *)g_LevelFile));
        g_LevelFile = 0;
    }
    g_LevelRequested = 0;
}

void Field_ReleaseLevel(void)
{
    Field_ReleaseLevelData();
    Field_ReleaseLevelPak();
}

int Field_LoadTexture(int id, int name)
{
    int result = TexBank_Load((char *)name, id, 0);
    return result;
}

int Field_LoadLists(void)
{
    int dirList = (int)File_Load((const char *)(&D_08A1FC50), 0, 0, -1, 0, 0);
    g_FieldDirList = dirList;
    int fileList = (int)File_Load((const char *)(&D_08A1FC6C), 0, 0, -1, 0, 0);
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
        File_Free((void *)g_FieldDirList);
        g_FieldDirList = 0;
    }
}

void Field_RequestMapPak(void *t, int areaId)
{
    char path[0x100];
    sprintf(path, D_08A1FDF0, areaId);
    Pak_Request(path, 0, -1, 0, 0);
}

struct O {
    char p[0x1C0];
    char name[0x40];
};

void Field_ReleaseMapPak(void *bgFieldArg)
{
    O *bgField = (O *)bgFieldArg;
    char path[0x100];
    struct FieldDirectory info;
    char subPath[0x80];
    sprintf(path, D_08A1FE04, g_GameState.area);
    Pak_ReleaseByName((int)path);
    Pak_Release((int)path);
    FieldDirectory_Ctor(&info);
    if (FieldDirectory_Find(g_GameState.area, &info) && info.nameCount > 0 && strlen(bgField->name)) {
        sprintf(subPath, D_08A1FE1C, bgField->name);
        Pak_ReleaseByName((int)subPath);
        Pak_Release((int)subPath);
        memset(bgField->name, 0, 0x40);
    }
    FieldDirectory_Dtor(&info, 2);
}

typedef struct Obj {
    char pad0[0x1C0];
    char name[1];
} Obj;

unsigned char Field_IsServantName(void *bgFieldArg)
{
    Obj *bgField = (Obj *)bgFieldArg;
    char *name = bgField->name;
    int result;
    if (strlen(name) == 0)
        return 0;
    result = 0;
    if (strstr(name, D_08A1FE58) != 0 || strstr(name, D_08A1FE5C) != 0 || strstr(name, D_08A1FE60) != 0 ||
        strstr(name, D_08A1FE64) != 0)
        result = 1;
    return result;
}

typedef struct Sub4C {
    char pad00[0x14];
    void *collision;
} Sub4C;

typedef struct Actor {
    char pad00[0x4C];
    Sub4C *shapeLink;
    char pad50[0x120];
    float x;
    float y;
    float z;
    char pad17C[0x18];
    float yaw;
    char pad198[0x44];
    void *collisionData;
    void *collision;
} Actor;

typedef struct Slot {
    Actor *owner;
    void *data;
    void *collision;
} Slot;

void Field_LoadFld(BgField *bgField, Actor *actor, int modelId)
{
    const char *table[0x1A];
    char buf0[0x100];
    char buf1[0x100];
    char buf2[0x100];
    Mat44A matrix;
    Vec4A pos;
    const char *name;
    char *match;
    int index;
    if (!actor) {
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
    sprintf(buf1, D_08A1FFC8, g_GameState.area);
    Path_StripExt(match, buf2);
    sprintf(buf0, D_08A1FFD8, buf1, buf2);
    for (int i = 0; i < bgField->modelCount; i++) {
        if (!((Slot *)bgField->partCollisions)[i].data) {
            ((Slot *)bgField->partCollisions)[i].data = CollisionData_Load(buf0, 0);
            actor->collisionData = ((Slot *)bgField->partCollisions)[i].data;
            ((Slot *)bgField->partCollisions)[i].owner = actor;
            index = i;
            break;
        }
    }
    if (index < 0 || index >= bgField->modelCount) {
        return;
    }
    Vfpu_Mat4Identity(&matrix);
    sceVfpuMatrix4RotY(&matrix, &matrix, actor->yaw);
    pos.x = actor->x;
    pos.y = actor->y;
    pos.z = actor->z;
    pos.w = 1.0f;
    Vfpu_Mat4Translate(&matrix, &matrix, &pos);
    if (actor->collisionData) {
        actor->collision = (void *)FieldAsset_AddCollision((int)actor->collisionData, 0, &matrix);
        ((Slot *)bgField->partCollisions)[index].collision =
            (void *)FieldAsset_AddCollision((int)actor->collisionData, 0, &matrix);
        actor->shapeLink->collision = ((Slot *)bgField->partCollisions)[index].collision;
    }
}

void Field_MakeSubMapPakName(FieldMapPack *fieldMapPack, int areaId, char *out, int a, int costume)
{
    FieldDirectory dir;
    int area;
    int chosen;
    FieldDirectory_Ctor(&dir);
    FieldDirectory_Find(areaId, &dir);
    area = g_Save.chosenServantId;
    chosen = costume;
    if (costume < 0)
        chosen = g_Save.chosenServantCostume;
    if (dir.hasServantVariant) {
        if (area == 0x11)
            sprintf(out, D_08A1FFF8, areaId, chosen);
        else if (area == 0x12)
            sprintf(out, D_08A2001C, areaId, chosen);
        else if (area == 0x13)
            sprintf(out, D_08A20040, areaId, chosen);
        else
            sprintf(out, D_08A20064, areaId, chosen);
    } else if (dir.hasVarVariant) {
        sprintf(out, D_08A20088, areaId, Var_Get(VAR_SAKURA_COSTUME));
    } else {
        sprintf(out, D_08A200AC, areaId);
    }
    FieldDirectory_Dtor(&dir, 2);
}

int Field_IsMapPakReady(void)
{
    int bgField;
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
    int bgField = BgField_Get();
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
    int bgField;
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
        BgField_LoadTextures((int)bgField, areaId);
}

void Field_ReleaseMapResources(void)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_ReleaseResources((int *)bgField);
}

int Field_LoadParamList(void)
{
    int table = (int)File_Load((const char *)(&D_08A20200), 0, 0, -1, 0, 0);
    g_FieldParamTable = table;
    return 0x1;
}

void Field_ReleaseParamList(void)
{
    if (g_FieldParamTable == 0) {
        return;
    }
    File_Free((void *)g_FieldParamTable);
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
    if (!(*(Table **)&g_FieldParamTable)) {
        return 0;
    }
    int i, count, found;
    table = (*(Table **)&g_FieldParamTable);
    found = 0;
    count = (*(Table **)&g_FieldParamTable)->count;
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
            kind = 1;
            if (bgField->residentKind == kind)
                return 0;
            bgField->residentKind = kind;
            sprintf(a, D_08A20220);
            Pak_Request(a, 0, -1, 0, 0);
        }
    } else {
        bgField = (BgField *)BgField_Get();
        if (bgField != 0) {
            kind = 2;
            if (bgField->residentKind == kind)
                return 0;
            bgField->residentKind = kind;
            sprintf(b, D_08A20238);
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
    int bgField;
    unsigned char path[256];

    bgField = BgField_Get();
    if (bgField != 0) {
        if (*(int *)(bgField + 0x1ac) == 1) {
            sprintf((char *)path, D_08A20250);
        } else {
            sprintf((char *)path, D_08A2026C);
        }
        Pak_ReleaseByName((int)path);
        Pak_Release((int)path);
    }
}

void Field_ReleaseResidentIfChanged(void)
{
    int bgField;
    int areaId;

    areaId = (*(int *)((char *)(Field_Get()) + 0x50));
    bgField = BgField_Get();
    if ((Area_IsDungeon(areaId) != 0) || (Area_UsesDungeonPaks(areaId) != 0)) {
        if ((bgField != 0) && ((*(int *)((char *)bgField + 0x1AC)) != 1)) {
            Field_ReleaseResidentData();
            Field_ReleaseResidentPak();
        }
    } else if ((bgField != 0) && ((*(int *)((char *)bgField + 0x1AC)) == 1)) {
        Field_ReleaseResidentData();
        Field_ReleaseResidentPak();
    }
}

void Field_ReleaseResidentData(void)
{
    if (((Arr1 *)&g_ResidentSoundBanks)->count > 0 && ((Arr1 *)&g_ResidentSoundBanks)->data) {
        int i;
        for (i = 0; i < ((Arr1 *)&g_ResidentSoundBanks)->count; i++) {
            if (((Arr1 *)&g_ResidentSoundBanks)->data[i]) {
                if (((Arr1 *)&g_ResidentSoundBanks)->data[i]->bankId >= 0) {
                    Sound_FreeBank((Sound *)g_Sound, ((Arr1 *)&g_ResidentSoundBanks)->data[i]->bankId);
                }
                if (((Arr1 *)&g_ResidentSoundBanks)->data[i]) {
                    Mem_Free(((Arr1 *)&g_ResidentSoundBanks)->data[i]);
                    ((Arr1 *)&g_ResidentSoundBanks)->data[i] = 0;
                }
                ((Arr1 *)&g_ResidentSoundBanks)->data[i] = 0;
            }
        }
        if (((Arr1 *)&g_ResidentSoundBanks)->data) {
            Mem_FreeHeap3(((Arr1 *)&g_ResidentSoundBanks)->data);
            ((Arr1 *)&g_ResidentSoundBanks)->data = 0;
        }
        ((Arr1 *)&g_ResidentSoundBanks)->data = 0;
    }
    if (g_ResidentEffects.count > 0 && g_ResidentEffects.data) {
        int i;
        for (i = 0; i < g_ResidentEffects.count; i++) {
            if (g_ResidentEffects.data[i]) {
                if (g_ResidentEffects.data[i]->pack) {
                    EffectSystem_RemovePack((int)g_ResidentEffects.data[i]->pack);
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

void Field_PlayEncounterEffectStub(void *arg0, int arg1)
{
}

int Field_Get(void)
{
    return (int)g_FieldScene;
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
    int scene = Field_Get();
    return (scene != 0);
}

void Field_Destroy(void)
{
    FieldScene_Destroy();
}

void Field_Unload(void)
{
    int scene = Field_Get();
    if (scene == 0) {
        return;
    }
    FieldScene_Unload((FieldScene *)scene);
    BgField_ReleaseMapPak();
}

int Field_GetInfo(void)
{
    int scene;
    int result;

    scene = Field_Get();
    result = 0;
    if (scene != 0) {
        result = scene + 0x48;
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

void Field_SetPointNames(int names)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene != 0) {
        scene->pointNames = (void *)names;
        return;
    }
}

int Field_GetPoint(int index, int out)
{
    int scene;
    int result;

    scene = Field_Get();
    result = 0;
    if (scene != 0) {
        result = (int)FieldScene_GetPoint(scene, index, (unsigned int *)out);
    }
    return result;
}

int Field_FindPoint(int name)
{
    int scene;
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
    int scene;

    if (areaId != -1) {
        scene = Field_Get();
        if (scene != 0) {
            (*(int *)((char *)scene + 0x50)) = areaId;
            if ((areaId == 0x20) || (areaId == 0x21)) {
                TexBank_SetUseEdram(0);
            } else {
                TexBank_SetUseEdram(1);
            }
            (*(int *)((char *)scene + 0x4C)) = 1;
        }
    }
}

int Field_GetScript(void)
{
    int scene;
    int result;

    scene = Field_Get();
    result = 0;
    if (scene != 0) {
        result = scene + 0x80;
    }
    return result;
}

void Field_CopyScript(Script *script)
{
    int fieldScript;
    unsigned int value;

    if ((((((unsigned int *)script) != (unsigned int *)0x0) && (fieldScript = Field_GetScript(), fieldScript != 0)) &&
            (*(int *)(fieldScript + 0x88) != 0)) &&
        (*(unsigned int *)(fieldScript + 0x4c) != 0)) {
        ((unsigned int *)script)[0x13] = *(unsigned int *)(fieldScript + 0x4c);
        ((unsigned int *)script)[0x12] = *(unsigned int *)(fieldScript + 0x48);
        ((unsigned int *)script)[0x22] = *(unsigned int *)(fieldScript + 0x88);
        value = *(unsigned int *)(fieldScript + 0x84);
        *((unsigned int *)script) = *((unsigned int *)script) | 0x60;
        ((unsigned int *)script)[0x21] = value;
    }
}

void Field_RequestArea(int areaId, int entryPoint)
{
    g_GameState.flags = (g_GameState.flags | 0x40000);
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
        scene->state = 13;
    } else
        scene->state = 8;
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
    int scene;
    int result;

    scene = Field_Get();
    result = 0;
    if (scene != 0) {
        result = FieldScene_RunScript(scene, scriptId);
    }
    return result;
}

void Field_StartBattle(int player, int enemy, int p2, int p3, float angle)
{
    int scene = Field_Get();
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

BattleParam Field_GetBattleParam(BattleParam *battleParam)
{
    BattleParam param;
    int scene = Field_Get();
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
    return *(BattleParam *)(scene + 0x160);
}

void Field_SetBattleParam(BattleParam *battleParam)
{
    void *scene = (void *)Field_Get();
    if (scene)
        FieldScene_SetBattleParam((FieldScene *)scene, battleParam);
}

struct S1;

struct S1 {
    char pad0[0x8];
    int perfectFlags;
};

void Field_RecordPerfectBattle(void *paramArg)
{
    S1 *param = (S1 *)paramArg;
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
    int scene;

    scene = Field_Get();
    if (scene != 0) {
        return FieldScene_UpdateFade((FieldScene *)scene);
    }
    return 1;
}

int Field_HasNoFade(void)
{
    int scene;

    scene = Field_Get();
    if (scene != 0) {
        return FieldScene_HasNoFade((FieldScene *)scene);
    }
    return 1;
}

typedef struct T T;

struct T {
    char pad[0x200];
    unsigned char scriptFlag;
};

void Field_SetScriptFlag(unsigned char flag)
{
    unsigned short new_var2;
    struct T *scene = (T *)(Field_Get());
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
    int hasFlag = Field_HasFlag(0x1);
    if (hasFlag == 0) {
        return;
    }
    ObjectiveTimer_Update();
}

void Field_ShowObjective(void)
{
    int dungeonNext;

    dungeonNext = DungeonNext_Get();
    if ((dungeonNext != 0) && (g_ObjectiveTimerState != 3) && (DungeonNext_IsShown((DungeonNext *)dungeonNext) == 0)) {
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0;
        g_ObjectiveTimerState = 3;
        DungeonNext_Show((DungeonNext *)DungeonNext_Get());
    }
}

void Field_HideObjective(void)
{
    g_ObjectiveTimerCount = 0;
    g_ObjectiveTimerLimit = 0;
    g_ObjectiveTimerState = 0;
    DungeonNext_Hide((DungeonNext *)DungeonNext_Get());
}

void Field_ShowObjectiveBriefly(void)
{
    int dungeonNext;

    dungeonNext = DungeonNext_Get();
    if ((dungeonNext != 0) && (g_ObjectiveTimerState != 6) && (DungeonNext_IsShown((DungeonNext *)dungeonNext) == 0)) {
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0;
        g_ObjectiveTimerState = 6;
        DungeonNext_Show((DungeonNext *)DungeonNext_Get());
    }
}

int Field_EscapedLastBattle(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        return param->outcome == 2;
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
    if (FieldObj_FindScriptEntry(-1, D_08A21198, &i, &j))
        FieldObj_New(g_FieldObjLists[2], i, j, (Vec3WA *)&pos, &scale, &rot, 0, 0);
    GameCamera_StartShakeEx(g_Camera, 4, 0x5A, 0.0f, 1.25f, 0.875f, 0.875f, 100.0f, 100.0f);
    Field_PlayEncounterEffectStub((X *)actor2, 0);
}
