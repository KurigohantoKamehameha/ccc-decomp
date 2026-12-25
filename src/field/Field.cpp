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
extern int Pak_PendingCount();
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
extern void GameCamera_StartShakeEx(void *, int, int, float, float, float, float, float, float);
}

void Field_ResetSceneFlags(void)
{
    int var_a0;
    int var_s0;
    GameState_SetAiValue(-1);
    var_s0 = 0x707;
    var_a0 = 0x707;
    do {
        var_a0 = var_s0;
        Flag_Set(var_a0, 0);
        var_s0 += 1;
    } while (var_s0 < 0x747);
}

int Field_RequestLevelPak(int id)
{
    BgField *bg;
    int lvl;
    if (Area_IsDungeon(id) != 0 || Area_UsesDungeonPaks(id) != 0) {
        bg = (BgField *)BgField_Get();
        if (bg != 0) {
            bg->fieldLevel = -1;
            if (bg->dungeonLevel == Area_GetChapter(id))
                return 0;
            lvl = Area_GetChapter(id);
            if (lvl == -1)
                return 0;
            bg->dungeonLevel = lvl;
            memset(D_08B6CA30, 0, 0x40);
            sprintf(D_08B6CA30, D_08A1FBC0, lvl);
            Pak_Request(D_08B6CA30, 0, -1, 0, 0);
        }
    } else {
        bg = (BgField *)BgField_Get();
        if (bg != 0) {
            bg->dungeonLevel = -1;
            if (bg->fieldLevel == Area_GetPakKind(id))
                return 0;
            lvl = Area_GetPakKind(id);
            bg->fieldLevel = lvl;
            if (lvl == -1)
                return 0;
            memset(D_08B6CA30, 0, 0x40);
            sprintf(D_08B6CA30, D_08A1FBD8, lvl);
            Pak_Request(D_08B6CA30, 0, -1, 0, 0);
        }
    }
    {
        int r = 1;
        g_LevelRequested = r;
        return r;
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
    char buf[0x100];
    memset(buf, 0, 0xFF);
    sprintf(buf, D_08A1FBF0, D_08B6CA30);
    Pak_ReleaseByName((int)buf);
    Pak_Release((int)(buf));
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

int Field_LoadTexture(int p0, int p1)
{
    int r0 = TexBank_Load((char *)p1, p0, 0);
    return r0;
}

int Field_LoadLists(void)
{
    int r0 = (int)File_Load((const char *)(&D_08A1FC50), 0, 0, -1, 0, 0);
    g_FieldDirList = r0;
    int r1 = (int)File_Load((const char *)(&D_08A1FC6C), 0, 0, -1, 0, 0);
    g_FieldFileList = (FieldFileList *)r1;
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
    return;
}

void Field_RequestMapPak(void *t, int a)
{
    char buf[0x100];
    sprintf(buf, D_08A1FDF0, a);
    Pak_Request(buf, 0, -1, 0, 0);
}

struct O {
    char p[0x1C0];
    char name[0x40];
};

void Field_ReleaseMapPak(void *oArg)
{
    O *o = (O *)oArg;
    char buf[0x100];
    struct FieldDirectory info;
    char buf2[0x80];
    sprintf(buf, D_08A1FE04, g_GameState.area);
    Pak_ReleaseByName((int)buf);
    Pak_Release((int)buf);
    FieldDirectory_Ctor(&info);
    if (FieldDirectory_Find(g_GameState.area, &info) && info.nameCount > 0 && strlen(o->name)) {
        sprintf(buf2, D_08A1FE1C, o->name);
        Pak_ReleaseByName((int)buf2);
        Pak_Release((int)buf2);
        memset(o->name, 0, 0x40);
    }
    FieldDirectory_Dtor(&info, 2);
}

typedef struct Obj {
    char pad0[0x1C0];
    char name[1];
} Obj;

unsigned char Field_IsServantName(void *oArg)
{
    Obj *o = (Obj *)oArg;
    char *s = o->name;
    int r;
    if (strlen(s) == 0)
        return 0;
    r = 0;
    if (strstr(s, D_08A1FE58) != 0 || strstr(s, D_08A1FE5C) != 0 || strstr(s, D_08A1FE60) != 0 ||
        strstr(s, D_08A1FE64) != 0)
        r = 1;
    return r;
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

void Field_LoadFld(BgField *bgField, Actor *actor, int id)
{
    const char *tbl[0x1A];
    char buf0[0x100];
    char buf1[0x100];
    char buf2[0x100];
    Mat44A m;
    Vec4A pos;
    const char *name;
    char *hit;
    int idx;
    if (!actor) {
        return;
    }
    memcpy(tbl, D_08A2B584, sizeof(tbl));
    name = (const char *)DesignData_GetModel((DesignData *)bgField->design, id);
    for (int i = 0; i < 0x1A; i++) {
        hit = strstr(name, tbl[i]);
        if (hit) {
            goto found;
        }
    }
    return;
found:
    idx = -1;
    sprintf(buf1, D_08A1FFC8, g_GameState.area);
    Path_StripExt(hit, buf2);
    sprintf(buf0, D_08A1FFD8, buf1, buf2);
    for (int i = 0; i < bgField->modelCount; i++) {
        if (!((Slot *)bgField->partCollisions)[i].data) {
            ((Slot *)bgField->partCollisions)[i].data = CollisionData_Load(buf0, 0);
            actor->collisionData = ((Slot *)bgField->partCollisions)[i].data;
            ((Slot *)bgField->partCollisions)[i].owner = actor;
            idx = i;
            break;
        }
    }
    if (idx < 0 || idx >= bgField->modelCount) {
        return;
    }
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotY(&m, &m, actor->yaw);
    pos.x = actor->x;
    pos.y = actor->y;
    pos.z = actor->z;
    pos.w = 1.0f;
    Vfpu_Mat4Translate(&m, &m, &pos);
    if (actor->collisionData) {
        actor->collision = (void *)FieldAsset_AddCollision((int)actor->collisionData, 0, &m);
        ((Slot *)bgField->partCollisions)[idx].collision =
            (void *)FieldAsset_AddCollision((int)actor->collisionData, 0, &m);
        actor->shapeLink->collision = ((Slot *)bgField->partCollisions)[idx].collision;
    }
}

void Field_MakeSubMapPakName(FieldMapPack *fieldMapPack, int path, char *out, int a, int sel)
{
    FieldDirectory d;
    int area;
    int v;
    FieldDirectory_Ctor(&d);
    FieldDirectory_Find(path, &d);
    area = g_Save.chosenServantId;
    v = sel;
    if (sel < 0)
        v = g_Save.chosenServantCostume;
    if (d.hasServantVariant) {
        if (area == 0x11)
            sprintf(out, D_08A1FFF8, path, v);
        else if (area == 0x12)
            sprintf(out, D_08A2001C, path, v);
        else if (area == 0x13)
            sprintf(out, D_08A20040, path, v);
        else
            sprintf(out, D_08A20064, path, v);
    } else if (d.hasVarVariant) {
        sprintf(out, D_08A20088, path, Var_Get(VAR_SAKURA_COSTUME));
    } else {
        sprintf(out, D_08A200AC, path);
    }
    FieldDirectory_Dtor(&d, 2);
}

int Field_IsMapPakReady(void)
{
    int temp_v0;
    int var_v0;

    temp_v0 = BgField_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = BgField_IsMapPakReady(temp_v0);
    }
    return var_v0;
}

void Field_RequestSubMapPak(int p0, int p1, int p2)
{
    int r0 = BgField_Get();
    if (r0 == 0) {
        return;
    }
    BgField_RequestSubMapPak((FieldMapPack *)r0, p0, p1, p2);
    return;
}

void Field_ReleaseSubMapPak(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_ReleaseSubMapPak((FieldMapPack *)p);
}

int Field_IsSubMapPakReady(void)
{
    int temp_v0;
    int var_v0;

    temp_v0 = BgField_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = BgField_IsSubMapPakReady(temp_v0);
    }
    return var_v0;
}

void Field_LoadMapTextures(int a)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_LoadTextures((int)p, a);
}

void Field_ReleaseMapResources(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_ReleaseResources((int *)p);
}

int Field_LoadParamList(void)
{
    int r0 = (int)File_Load((const char *)(&D_08A20200), 0, 0, -1, 0, 0);
    g_FieldParamTable = r0;
    return 0x1;
}

void Field_ReleaseParamList(void)
{
    if (g_FieldParamTable == 0) {
        return;
    }
    File_Free((void *)g_FieldParamTable);
    g_FieldParamTable = 0;
    return;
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
    Table *d020;
    int y40;
    FieldView *e;
    if (!(*(Table **)&g_FieldParamTable)) {
        return 0;
    }
    int i, n, r;
    d020 = (*(Table **)&g_FieldParamTable);
    r = 0;
    n = (*(Table **)&g_FieldParamTable)->count;
    e = (FieldView *)(1 + d020);
    for (i = 0; i < n; i++, e++) {
        if (e->id == id) {
            *((FieldView *)out) = *e;
            y40 = 1;
            r = y40;
            break;
        }
    }
    return r;
}

int Field_RequestResidentPak(int id)
{
    char a[256], b[256];
    int k;
    BgField *bg;
    if (Area_IsDungeon(id) != 0 || Area_UsesDungeonPaks(id) != 0) {
        bg = (BgField *)BgField_Get();
        if (bg != 0) {
            k = 1;
            if (bg->residentKind == k)
                return 0;
            bg->residentKind = k;
            sprintf(a, D_08A20220);
            Pak_Request(a, 0, -1, 0, 0);
        }
    } else {
        bg = (BgField *)BgField_Get();
        if (bg != 0) {
            k = 2;
            if (bg->residentKind == k)
                return 0;
            bg->residentKind = k;
            sprintf(b, D_08A20238);
            Pak_Request(b, 0, -1, 0, 0);
        }
    }
    {
        int r = 1;
        g_ResidentRequested = r;
        return r;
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
    int iVar1;
    unsigned char auStack_110[256];

    iVar1 = BgField_Get();
    if (iVar1 != 0) {
        if (*(int *)(iVar1 + 0x1ac) == 1) {
            sprintf((char *)auStack_110, D_08A20250);
        } else {
            sprintf((char *)auStack_110, D_08A2026C);
        }
        Pak_ReleaseByName((int)auStack_110);
        Pak_Release((int)auStack_110);
    }
    return;
}

void Field_ReleaseResidentIfChanged(void)
{
    int temp_s0;
    int temp_s1;

    temp_s1 = (*(int *)((char *)(Field_Get()) + 0x50));
    temp_s0 = BgField_Get();
    if ((Area_IsDungeon(temp_s1) != 0) || (Area_UsesDungeonPaks(temp_s1) != 0)) {
        if ((temp_s0 != 0) && ((*(int *)((char *)temp_s0 + 0x1AC)) != 1)) {
            Field_ReleaseResidentData();
            Field_ReleaseResidentPak();
        }
    } else if ((temp_s0 != 0) && ((*(int *)((char *)temp_s0 + 0x1AC)) == 1)) {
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

void Field_SetSkipNext(unsigned char x)
{
    g_FieldSkipNext = x;
}

unsigned char Field_GetSkipNext(void)
{
    return g_FieldSkipNext;
}

int Field_IsActive(void)
{
    int r0 = Field_Get();
    return (r0 != 0);
}

void Field_Destroy(void)
{
    FieldScene_Destroy();
}

void Field_Unload(void)
{
    int r0 = Field_Get();
    if (r0 == 0) {
        return;
    }
    FieldScene_Unload((FieldScene *)r0);
    BgField_ReleaseMapPak();
    return;
}

int Field_GetInfo(void)
{
    int temp_v0;
    int var_v0;

    temp_v0 = Field_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = temp_v0 + 0x48;
    }
    return var_v0;
}

void Field_SetFlag(int p0)
{
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 == 0) {
        return;
    }
    r0->flags = (r0->flags | p0);
    return;
}

int Field_GetFlags(void)
{
    int ret;
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 != 0) {
        ret = r0->flags;
    } else {
        ret = 0x0;
    }
    return ret;
}

void Field_ClearFlag(int p0)
{
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 == 0) {
        return;
    }
    r0->flags = (r0->flags & (~p0));
    return;
}

int Field_HasFlag(int p0)
{
    int ret;
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 == 0) {
        ret = 0x0;
    } else {
        ret = ((r0->flags & p0) != 0);
    }
    return ret;
}

void Field_SetPointTable(int p0)
{
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 != 0) {
        r0->pointTable = p0;
        return;
    }
    return;
}

void Field_SetPointNames(int p0)
{
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 != 0) {
        r0->pointNames = (void *)(p0);
        return;
    }
    return;
}

int Field_GetPoint(int arg0, int arg1)
{
    int temp_v0;
    int var_v0;

    temp_v0 = Field_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = (int)FieldScene_GetPoint(temp_v0, arg0, (unsigned int *)arg1);
    }
    return var_v0;
}

int Field_FindPoint(int arg0)
{
    int temp_v0;
    int var_v0;

    temp_v0 = Field_Get();
    var_v0 = -1;
    if (temp_v0 != 0) {
        var_v0 = FieldScene_FindPoint((FieldScene *)temp_v0, (char *)arg0);
    }
    return var_v0;
}

void Field_SetArea(int arg0)
{
    int temp_v0;

    if (arg0 != -1) {
        temp_v0 = Field_Get();
        if (temp_v0 != 0) {
            (*(int *)((char *)temp_v0 + 0x50)) = arg0;
            if ((arg0 == 0x20) || (arg0 == 0x21)) {
                TexBank_SetUseEdram(0);
            } else {
                TexBank_SetUseEdram(1);
            }
            (*(int *)((char *)temp_v0 + 0x4C)) = 1;
        }
    }
}

int Field_GetScript(void)
{
    int temp_v0;
    int var_v0;

    temp_v0 = Field_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = temp_v0 + 0x80;
    }
    return var_v0;
}

void Field_CopyScript(Script *script)
{
    int iVar1;
    unsigned int uVar2;

    if ((((((unsigned int *)script) != (unsigned int *)0x0) && (iVar1 = Field_GetScript(), iVar1 != 0)) &&
            (*(int *)(iVar1 + 0x88) != 0)) &&
        (*(unsigned int *)(iVar1 + 0x4c) != 0)) {
        ((unsigned int *)script)[0x13] = *(unsigned int *)(iVar1 + 0x4c);
        ((unsigned int *)script)[0x12] = *(unsigned int *)(iVar1 + 0x48);
        ((unsigned int *)script)[0x22] = *(unsigned int *)(iVar1 + 0x88);
        uVar2 = *(unsigned int *)(iVar1 + 0x84);
        *((unsigned int *)script) = *((unsigned int *)script) | 0x60;
        ((unsigned int *)script)[0x21] = uVar2;
    }
    return;
}

void Field_RequestArea(int p0, int p1)
{
    g_GameState.flags = (g_GameState.flags | 0x40000);
    g_GameState.nextArea = p0;
    g_GameState.entryPoint = p1;
}

void Field_ChangeArea(int a)
{
    struct FieldScene *f = (FieldScene *)Field_Get();
    if (!f)
        return;
    f->areaId = a;
    if (a == 0x20 || a == 0x21)
        TexBank_SetUseEdram(0);
    else
        TexBank_SetUseEdram(1);
    if (f->fadeOutFrames > 0) {
        if (!f->whiteFade)
            ScreenFx_StartFieldFade(0, 0xFF000000, f->fadeOutFrames);
        else
            ScreenFx_StartFieldFade(0xFFFFFF, 0xFFFFFFFF, f->fadeOutFrames);
        f->state = 13;
    } else
        f->state = 8;
}

void Field_SetScriptTable(int p0)
{
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 != 0) {
        r0->scriptTable = p0;
        return;
    }
    return;
}

int Field_RunScript(int arg0)
{
    int temp_v0;
    int var_v0;

    temp_v0 = Field_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = FieldScene_RunScript(temp_v0, arg0);
    }
    return var_v0;
}

void Field_StartBattle(int p0, int p1, int p2, int p3, float x0)
{
    int r0 = Field_Get();
    if (r0 == 0) {
        return;
    }
    if (p0 == 0) {
        return;
    }
    if (p1 == 0) {
        return;
    }
    FieldScene_StartBattle((FieldScene *)r0, (Actor *)p0, (Actor *)p1, p2, p3, x0);
    return;
}

BattleParam Field_GetBattleParam(BattleParam *battleParam)
{
    BattleParam s;
    int p = Field_Get();
    int k;
    if (p == 0) {
        s.outcome = 0;
        s.actionCount = 0;
        s.perfectFlags = 0;
        s.battleId = -1;
        s.flags = 0;
        for (k = 0; k < 4; k++) {
            s.slotIds[k] = -1;
            s.paramIds[k] = -1;
            s.unitParams[k] = 0;
            s.f38[k] = -1;
            s.modelVariants[k] = 1;
            s.costumes[k] = -1;
            s.paramOffsets[k] = 0;
        }
        s.battleArea = 0x82;
        s.turnLimit = 0;
        return s;
    }
    return *(BattleParam *)(p + 0x160);
}

void Field_SetBattleParam(BattleParam *battleParam)
{
    void *p = (void *)Field_Get();
    if (p)
        FieldScene_SetBattleParam((FieldScene *)p, battleParam);
}

struct S1;

struct S1 {
    char pad0[0x8];
    int perfectFlags;
};

void Field_RecordPerfectBattle(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    if ((p0->perfectFlags & 0x1) == 0) {
        return;
    }
    int r0 = Var_Get(VAR_STORY_PROGRESS);
    if (r0 != 0x83E) {
        return;
    }
    Flag_Set(FLAG_PERFECT_BATTLE, 0x1);
    return;
}

int Field_GetEnemyKind(void)
{
    int ret;
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 != 0) {
        ret = r0->enemyKind;
    } else {
        ret = -1;
    }
    return ret;
}

void Field_StartFadeIn(void)
{
    void *p = (void *)Field_Get();
    if (p)
        FieldScene_StartFadeIn((FieldScene *)p);
}

void Field_ClearFade(void)
{
    void *p = (void *)Field_Get();
    if (p)
        FieldScene_ClearFade((FieldScene *)p);
}

int Field_UpdateFade(void)
{
    int temp_v0;

    temp_v0 = Field_Get();
    if (temp_v0 != 0) {
        return FieldScene_UpdateFade((FieldScene *)temp_v0);
    }
    return 1;
}

int Field_HasNoFade(void)
{
    int temp_v0;

    temp_v0 = Field_Get();
    if (temp_v0 != 0) {
        return FieldScene_HasNoFade((FieldScene *)temp_v0);
    }
    return 1;
}

typedef struct T T;

struct T {
    char pad[0x200];
    unsigned char scriptFlag;
};

extern void Field_SetScriptFlag(unsigned char a)
{
    unsigned short new_var2;
    struct T *t = (T *)(Field_Get());
    unsigned char new_var;
    new_var = a;
    if (t) {
        new_var2 = new_var;
        t->scriptFlag = new_var2;
    }
}

int Field_GetScriptFlag(void)
{
    int ret;
    FieldScene *r0 = (FieldScene *)Field_Get();
    if (r0 != 0) {
        ret = r0->scriptFlag;
    } else {
        ret = 0x0;
    }
    return ret;
}

void Field_UpdateObjectiveTimer(void)
{
    int r0 = Field_HasFlag(0x1);
    if (r0 == 0) {
        return;
    }
    ObjectiveTimer_Update();
    return;
}

void Field_ShowObjective(void)
{
    int temp_v0;

    temp_v0 = DungeonNext_Get();
    if ((temp_v0 != 0) && (g_ObjectiveTimerState != 3) && (DungeonNext_IsShown((DungeonNext *)temp_v0) == 0)) {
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
    int temp_v0;

    temp_v0 = DungeonNext_Get();
    if ((temp_v0 != 0) && (g_ObjectiveTimerState != 6) && (DungeonNext_IsShown((DungeonNext *)temp_v0) == 0)) {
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
    Vec3W m;
    Vec3Copy h, d;
    Vec3W pos;
    Vec4 scale;
    Vec4 rot;
    int i, j;
    Sub(d, ((X *)actor2)->pos, ((X *)actor)->pos);
    Scale(h, d, 0.5f);
    Add(m, ((X *)actor)->pos, h);
    pos = m;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    if (FieldObj_FindScriptEntry(-1, D_08A21198, &i, &j))
        FieldObj_New((Obj8E0 *)g_FieldObjLists[2], i, j, &pos, (Vec3W *)&scale, (Vec3W *)&rot, 0, 0);
    GameCamera_StartShakeEx(g_Camera, 4, 0x5A, 0.0f, 1.25f, 0.875f, 0.875f, 100.0f, 100.0f);
    Field_PlayEncounterEffectStub((X *)actor2, 0);
}
