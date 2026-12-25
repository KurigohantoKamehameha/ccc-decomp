#include "game/bg_field.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/bg_field_globals.h"
#include "game/bg_field_model.h"
#include "game/bg_model_list_funcs.h"
#include "game/bg_sound_bank_list_funcs.h"
#include "game/bust_tex_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_res_funcs.h"
#include "game/collision_data_funcs.h"
#include "game/collision_funcs.h"
#include "game/collision_group_funcs.h"
#include "game/color_anim_funcs.h"
#include "game/design_data_funcs.h"
#include "game/dungeon_icon_funcs.h"
#include "game/dungeon_map.h"
#include "game/field_directory.h"
#include "game/field_directory_funcs.h"
#include "game/field_funcs.h"
#include "game/field_model.h"
#include "game/field_model_funcs.h"
#include "game/field_model_slot_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/file_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/game_flags.h"
#include "game/game_funcs.h"
#include "game/libc_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/pak_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/palette_list.h"
#include "game/palette_list_funcs.h"
#include "game/part_collision.h"
#include "game/path_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/save.h"
#include "game/screen_filter.h"
#include "game/screen_filter_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" {
extern char D_08A1FE48[1];
extern char D_08A1FE4C[1];
void *__vec_new(void *, int, int, void (*)(void *));
void __vec_delete(void *, int, int, void *, int, int);
void Model_Reset(void *);
}

void BgField_DrawBlobShadows(void)
{
    ActorMgr_DrawBlobShadows();
}

bool BgField_CreateInstance(void)
{
    if (!g_BgField) {
        struct BgField *bgField = 0;
        struct BgField *p = (struct BgField *)Mem_New(0x200);
        if (p) {
            BgField_Ctor(p);
            bgField = p;
        }
        g_BgField = bgField;
    }
    return g_BgField != 0;
}

void BgField_DestroyInstance(void)
{
    if (!(g_BgField == 0)) {
        BgField_Dtor((void *)g_BgField, 0x3);
        g_BgField = 0;
    }
    g_BgField = 0;
}

int BgField_Get(void)
{
    return (int)g_BgField;
}

int BgField_IsMapPakReady(int a)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void BgField_RequestSubMapPak(FieldMapPack *fieldMapPack, int path, int a, int b)
{
    FieldDirectory d;
    char name[0x80];
    FieldDirectory_Ctor(&d);
    if (FieldDirectory_Find(path, &d) != 0 && d.nameCount > 0) {
        Field_MakeSubMapPakName(fieldMapPack, path, name, a, b);
        Path_StripExt(name, name);
        Pak_Request(name, 0, -1, 0, 0);
        memset(fieldMapPack->pak, 0, 0x40);
        memcpy(fieldMapPack->pak, name, 0x40);
    }
    FieldDirectory_Dtor(&d, 2);
}

void BgField_ReleaseSubMapPak(FieldMapPack *fieldMapPack)
{
    FieldDirectory d;
    char path[0x80];
    FieldDirectory_Ctor(&d);
    if (FieldDirectory_Find(g_GameState.area, &d) != 0 && d.nameCount > 0 && strlen(fieldMapPack->pak) != 0) {
        sprintf(path, D_08A1FE1C, fieldMapPack->pak);
        Pak_ReleaseByName((int)path);
        Pak_Release((int)path);
        memset(fieldMapPack->pak, 0, 0x40);
    }
    FieldDirectory_Dtor(&d, 2);
}

int BgField_IsSubMapPakReady(int a)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void BgField_LoadTextures(int a, int path)
{
    FieldDirectory d;
    int i;
    FieldDirectory_Ctor(&d);
    if (FieldDirectory_Find(path, &d) != 0 && d.nameCount > 0) {
        for (i = 0; i < d.nameCount; i++) {
            char *name = d.names[i];
            char *ext = Path_GetExt(name);
            int id;
            if (strstr(name, D_08A1FE24) != 0) {
                id = BustTex_FindIdByPath(name);
                if (id >= 0)
                    TexBank_Load(name, id, 0);
            } else if (strstr(ext, D_08A1FE34) == 0) {
                id = DungeonIcon_FindIdByPath(name);
                if (id >= 0)
                    TexBank_Load(name, id, 0);
            }
        }
    }
    FieldDirectory_Dtor(&d, 2);
}

void BgField_ReleaseResources(int *path)
{
    FieldDirectory d;
    int i;
    FieldDirectory_Ctor(&d);
    if (FieldDirectory_Find(*path, &d) != 0 && d.nameCount > 0) {
        for (i = 0; i < d.nameCount; i++) {
            char *name = d.names[i];
            char *ext = Path_GetExt(name);
            int id;
            if (strcmp(ext, D_08A1FE48) == 0) {
                Actor_FindByName(D_08A1FE4C);
            } else if (strcmp(ext, D_08A1FE54) == 0 && strstr(name, D_08A1FE24) != 0) {
                id = BustTex_FindIdByPath(name);
                if (id >= 0)
                    TexBank_Free(id);
            } else if (strcmp(ext, D_08A1FE54) == 0 && strstr(name, D_08A1FE34) != 0) {
                id = DungeonIcon_FindIdByPath(name);
                if (id >= 0)
                    TexBank_Free(id);
            }
        }
    }
    FieldDirectory_Dtor(&d, 2);
}

void BgField_Update(BgField *bgField)
{
    if (((struct DungeonMap *)bgField->map)) {
        struct Vec3WA pos;
        void *act = Actor_FindByKind(g_Camera->actorKind);
        int n, i;
        if (act) {
            Actor_GetPos((Actor *)act, &pos);
        } else {
            struct Vec3WA tmp;
            struct Vec3WA *pt = &tmp;
            tmp.x = g_Camera->target.x;
            tmp.y = g_Camera->target.y;
            tmp.z = g_Camera->target.z;
            pos = tmp;
        }
        BgField_CollectParts(bgField, &pos, 4.0f);
        n = DesignData_GetModelCount((DesignData *)(((struct DungeonMap *)bgField->map)->design));
        for (i = 0; i < n; i++) {
            struct FieldModel *model = ((struct FieldModel **)((struct DungeonMap *)bgField->map)->models)[i];
            if (model && (model->flags & 2)) {
                Model_UpdateMaterialAnim((Model *)model->models);
            }
        }
    }
    FieldObj_UpdateIfRunning();
    if (((int)bgField->flags) & 1) {
        if (g_GameState.flags & GAME_DUNGEON) {
            BgField_UpdateDungeonModels(bgField);
        } else {
            BgField_UpdateModels(bgField);
        }
    } else {
        BgField_UpdateModels(bgField);
    }
    BgField_UpdatePaletteFade(bgField);
    BgField_UpdateColorFade(bgField);
}

void BgField_Draw(BgField *bgField)
{
    GameCamera_ApplyViewport((GameCamera *)g_Camera, 0);
    if (!(bgField->flags & 1))
        BgField_DrawModels(bgField);
    else if (g_GameState.flags & GAME_DUNGEON)
        BgField_DrawDungeon(bgField);
    else
        BgField_DrawModels(bgField);
}

struct Obj {
    char pad[0x20];
    char sub[0x68];
    int fogEnabled;
    int fogColor;
    float fogNear;
    float fogFar;
    char pad2[0xC];
    int lightOn;
    char pad3[8];
    Pos3W lightDirection;
    Pos3W lightPosition;
    int shadowColor;
    char pad4[0xC];
    int waveOn;
    float waveAmplitude;
    float waveSpeed;
    int pad5;
    int dungeonAnimStep;
    int waveColor;
};

void BgField_ResetState(void *oArg)
{
    Obj *object = (Obj *)oArg;
    object->lightOn = 1;
    object->lightDirection = Pos3W(0.0f, 0.93969297f, 0.34202f);
    object->lightPosition = Pos3W(0.0f, 0.0f, 0.0f);
    object->shadowColor = 0x80FFFFFF;
    object->fogEnabled = 0;
    object->fogNear = 0.0f;
    object->fogFar = 1000.0f;
    object->fogColor = 0;
    object->waveOn = 0;
    object->waveAmplitude = 0.0f;
    object->dungeonAnimStep = 0;
    object->waveSpeed = 0.0f;
    object->waveColor = 0;
    CollisionGroup_Init((CollisionGroup *)object->sub);
}

void BgField_DrawAnimatedPass(BgField *bgField)
{
    int r0 = CharaRes_AllReady();
    if (r0 == 0) {
        return;
    }
    if (bgField->map == 0) {
        return;
    }
    int r1 = Field_HasFlag(0x8000);
    if (r1 != 0) {
        return;
    }
    BgField_DrawAnimatedParts(0);
}

struct V {
    float x, y, z;
    int w;

    V() {}

    V(float a, float b, float c) : x(a), y(b), z(c) {}

    V(const Vec3 &p) : x(p.x), y(p.y), z(p.z) {}
};

struct A {
    char p[0xA40];
    V pos;
};

struct G {
    char p[0x330];
    Vec3 pos;
    char q[0x3BC - 0x33C];
    int kind;
};

void BgField_DrawOpaquePass(BgField *bgField)
{
    if (!CharaRes_AllReady())
        return;
    if (!bgField->map)
        return;
    if (Field_HasFlag(0x8000))
        return;
    V v(0.0f, 0.0f, 0.0f);
    A *a = (A *)Actor_FindByKind(((G *)g_Camera)->kind);
    if (a)
        v = a->pos;
    else
        v = V(((G *)g_Camera)->pos);
    if (BgField_IsDrawStep())
        BgField_DrawOpaquePartList(bgField, &v);
}

typedef struct Info {
    int id;
    int bloomBrightness;
    int bloomSmoothing;
    int bloomAlpha;
    unsigned char bloomOn;
    char pad0[3];
    char filterColors[0x30];
    int filterBlend;
    unsigned char filterOn;
    char pad1[3];
    int shadowColor;
    Vec3 lightDirection;
    Vec3 lightPosition;
    unsigned char lightOn;
    char pad2[3];
    Vec3 poisonRate;
    int poisonOn;
} Info;

void BgField_ApplyParam(BgField *bgField, int id)
{
    Info info;
    ScreenFilter *screenFilter;
    if (!Field_FindParam(id, (FieldView *)&info))
        return;
    if (info.bloomOn) {
        g_GameState.screenParams[0] = info.bloomOn;
        g_GameState.screenParams[1] = info.bloomBrightness;
        g_GameState.screenParams[2] = info.bloomSmoothing;
        g_GameState.screenParams[3] = info.bloomAlpha;
    }
    if (info.filterOn && (screenFilter = (ScreenFilter *)ScreenFilter_Get()) != 0) {
        screenFilter->on = info.filterOn;
        screenFilter->blend = info.filterBlend;
        memcpy(screenFilter->colors, info.filterColors, sizeof(screenFilter->colors));
    }
    if (info.lightOn) {
        bgField->light.enabled = info.lightOn;
        bgField->light.direction.x = info.lightDirection.x;
        bgField->light.direction.y = info.lightDirection.y;
        bgField->light.direction.z = info.lightDirection.z;
        bgField->light.position.x = info.lightPosition.x;
        bgField->light.position.y = info.lightPosition.y;
        bgField->light.position.z = info.lightPosition.z;
        bgField->light.shadowColor = info.shadowColor;
    }
    if (info.poisonOn) {
        bgField->poisonRate.x = info.poisonRate.x;
        bgField->poisonRate.y = info.poisonRate.y;
        bgField->poisonRate.z = info.poisonRate.z;
    }
}

typedef struct Cmd {
    int op;
    int a;
    float x;
    float y;
} Cmd;

inline void Put(BgField *bgField)
{
    float x = bgField->fogNear;
    float y = bgField->fogFar;
    int a = bgField->fogColor;
    Cmd *cmd = (Cmd *)*g_RenderQueue;
    cmd->op = 4;
    cmd->a = a;
    cmd->x = x;
    cmd->y = y;
    *g_RenderQueue += 0x10;
    *(int *)*g_RenderQueue = 0;
}

void BgField_ApplyFog(BgField *bgField)
{
    RenderQueue_Select(1);
    Put(bgField);
    RenderQueue_Select(0);
    Put(bgField);
    RenderQueue_Flush();
}

void BgField_SetVisible(BgField *bgField, int arg1)
{
    int temp_a0;
    int var_a0;
    int var_s2;

    var_s2 = 0;
    do {
        if (arg1 != 0) {
            BgField_ShowModel(bgField, var_s2);
        } else {
            BgField_HideModel(bgField, var_s2);
        }
        var_s2 += 1;
    } while (var_s2 < 5);
    temp_a0 = (*(int *)((char *)bgField + 4));
    if (arg1 != 0) {
        var_a0 = temp_a0 & ~2;
    } else {
        var_a0 = temp_a0 | 2;
    }
    (*(int *)((char *)bgField + 4)) = var_a0;
}

int BgField_IsHidden(BgField *bgField)
{
    return ((bgField->flags & 0x2) != 0);
}

void BgField_SetTrapEnterSub(BgField *bgField, int x)
{
    bgField->trapEnterSub = x;
}

void BgField_SetTrapLeaveSub(BgField *bgField, int x)
{
    bgField->trapLeaveSub = x;
}

void BgField_SetTrapsEnabled(BgField *bgField, int p1)
{
    if (!((p1 & 0xFF) == 0)) {
        bgField->flags = (bgField->flags | 0x4);
        return;
    }
    bgField->flags = (bgField->flags & -5);
}

struct CtorObj {
    int id, flags;
    BgFieldModel *entries;
    int map, partCollisions, collision, shadowCollision, shadowSeen;
    char pad20[0x60];
    int design, navigation, fogEnabled;
    unsigned int fogColor;
    float fogNear, fogFar;
    int f98, f9C, lightBox, lightOn, fA8, fAC;
    float lightDirX, lightDirY, lightDirZ, fBC;
    float lightPosX, lightPosY, lightPosZ, fCC;
    int shadowColor;
    char padD4[0xC];
    int waveOn;
    float waveAmplitude, waveSpeed;
    int dungeonAnimTime, dungeonAnimStep, waveColor, waveFlash;
    float waveFade, waveSteps, poisonRateX, poisonRateY, poisonRateZ;
    BgFieldPalette slots[5];
    int mainModels[3];
    int frontModels[9];
    int soundBanks;
    int soundBanksEnd;
    unsigned int soundBanksLimit;
    int paletteFrom, paletteTo, paletteTime, paletteDuration;
    char paletteFadeActive;
    char pad185[3];
    int colorFrom, colorTo, colorTime, colorDuration;
    char colorFadeActive;
    char pad199[3];
    int baseAmbient, modelCount, dungeonLevel, fieldLevel, residentKind, f1B0, trapEnterSub;
    char pad1B8[8];
    char pakPath[0x40];
};

void *BgField_Ctor(BgField *bgField)
{
    const int none = -1;
    int *p138, *p144, *p168;
    ((CtorObj *)bgField)->id = none;
    ((CtorObj *)bgField)->flags = 0;
    ((CtorObj *)bgField)->entries = 0;
    ((CtorObj *)bgField)->map = 0;
    ((CtorObj *)bgField)->partCollisions = 0;
    ((CtorObj *)bgField)->collision = 0;
    ((CtorObj *)bgField)->shadowCollision = 0;
    ((CtorObj *)bgField)->shadowSeen = 0;
    ((CtorObj *)bgField)->design = 0;
    ((CtorObj *)bgField)->navigation = 0;
    ((CtorObj *)bgField)->fogEnabled = 0;
    ((CtorObj *)bgField)->fogColor = 0xFFFFFFFF;
    ((CtorObj *)bgField)->fogNear = 0.0f;
    ((CtorObj *)bgField)->fogFar = 0.0f;
    ((CtorObj *)bgField)->f98 = 0;
    ((CtorObj *)bgField)->lightBox = 0;
    ((CtorObj *)bgField)->lightOn = 0;
    ((CtorObj *)bgField)->lightDirX = 0.0f;
    ((CtorObj *)bgField)->lightDirY = 0.0f;
    ((CtorObj *)bgField)->lightDirZ = 0.0f;
    ((CtorObj *)bgField)->lightPosX = 0.0f;
    ((CtorObj *)bgField)->lightPosY = 0.0f;
    ((CtorObj *)bgField)->lightPosZ = 0.0f;
    ((CtorObj *)bgField)->shadowColor = none;
    ((CtorObj *)bgField)->waveOn = 0;
    ((CtorObj *)bgField)->waveAmplitude = 0.0f;
    ((CtorObj *)bgField)->waveSpeed = 0.0f;
    ((CtorObj *)bgField)->dungeonAnimTime = 0;
    ((CtorObj *)bgField)->dungeonAnimStep = 0;
    ((CtorObj *)bgField)->waveColor = none;
    ((CtorObj *)bgField)->waveFlash = 0;
    ((CtorObj *)bgField)->waveFade = 0.0f;
    ((CtorObj *)bgField)->waveSteps = 0.0f;
    ((CtorObj *)bgField)->poisonRateX = 0.0f;
    ((CtorObj *)bgField)->poisonRateY = 0.0f;
    ((CtorObj *)bgField)->poisonRateZ = 0.0f;
    __vec_new(((CtorObj *)bgField)->slots, 5, 8, (void (*)(void *))PaletteList_Ctor);
    ((CtorObj *)bgField)->mainModels[0] = 0;
    ((CtorObj *)bgField)->mainModels[1] = 0;
    ((CtorObj *)bgField)->mainModels[2] = 0;
    ((CtorObj *)bgField)->frontModels[0] = 0;
    ((CtorObj *)bgField)->frontModels[1] = 0;
    ((CtorObj *)bgField)->frontModels[2] = 0;
    ((CtorObj *)bgField)->frontModels[3] = 0;
    ((CtorObj *)bgField)->frontModels[4] = 0;
    ((CtorObj *)bgField)->frontModels[5] = 0;
    ((CtorObj *)bgField)->frontModels[6] = 0;
    ((CtorObj *)bgField)->frontModels[7] = 0;
    ((CtorObj *)bgField)->frontModels[8] = 0;
    ((CtorObj *)bgField)->soundBanks = 0;
    ((CtorObj *)bgField)->soundBanksEnd = 0;
    ((CtorObj *)bgField)->soundBanksLimit = 0;
    ((CtorObj *)bgField)->paletteFrom = none;
    ((CtorObj *)bgField)->paletteTo = none;
    ((CtorObj *)bgField)->paletteTime = 0;
    ((CtorObj *)bgField)->paletteDuration = 0;
    ((CtorObj *)bgField)->paletteFadeActive = 0;
    ((CtorObj *)bgField)->colorFrom = none;
    ((CtorObj *)bgField)->colorTo = none;
    ((CtorObj *)bgField)->colorTime = 0;
    ((CtorObj *)bgField)->colorDuration = 0;
    ((CtorObj *)bgField)->colorFadeActive = 0;
    ((CtorObj *)bgField)->baseAmbient = 0;
    ((CtorObj *)bgField)->modelCount = 0;
    ((CtorObj *)bgField)->dungeonLevel = none;
    ((CtorObj *)bgField)->residentKind = 0;
    ((CtorObj *)bgField)->f1B0 = none;
    p138 = ((CtorObj *)bgField)->mainModels;
    p144 = ((CtorObj *)bgField)->frontModels;
    p168 = &((CtorObj *)bgField)->soundBanks;
    ((CtorObj *)bgField)->trapEnterSub = none;
    memset(((CtorObj *)bgField)->pakPath, 0, 0x40);
    ((CtorObj *)bgField)->entries = (BgFieldModel *)__vec_new(0, 5, 0x6C0, (void (*)(void *))FieldModelSlot_Ctor);
    {
        int j;
        BgFieldModel *model;
        for (j = 0; j < 5; j++) {
            model = &((CtorObj *)bgField)->entries[j];
            if (model)
                model->flags = 0;
            ((CtorObj *)bgField)->slots[j].entries = (void *)0;
            ((CtorObj *)bgField)->slots[j].count = 0;
        }
    }
    BgField_ResetState((CtorObj *)bgField);
    BgField_ReserveParts((int)((CtorObj *)bgField));
    BgField_ClearParts((BgFieldView *)((CtorObj *)bgField));
    ((CtorObj *)bgField)->soundBanksEnd = ((CtorObj *)bgField)->soundBanks;
    BgSoundBankList_Reserve(p168, 10);
    BgModelList_Reserve(p138, 5);
    BgModelList_Reserve(p144, 5);
    return ((CtorObj *)bgField);
}

struct Item {
    char pad0[0x30];
    char model[0x230];
};

struct Block {
    char data[0x30];
};

template <class T> struct Vector {
    T *first, *last, *limit;
};

struct DtorObj {
    char pad0[8];
    void *cells;
    char padC[0x104];
    char slots[0x28];
    Vector<int> mainModels;
    Vector<int> frontModels;
    Vector<Block> blocks;
    Vector<Item> items;
    Vector<int> soundBanks;
};

static inline void DestroyModel(char *m)
{
    Model_Unload((Model *)m);
    Model_Dtor((Model *)m, 2);
}

static inline void Destroy(Item *item)
{
    if (item)
        DestroyModel(item->model);
}

static inline void DestroyRange(Item *item, Item *b)
{
    Item *last = b;
    Item *p = item;
    for (; p != last; p++)
        Destroy(p);
}

static inline void DestroyRange(Block *block, Block *b)
{
    Block *p = block;
    for (; p != b; p++)
        ;
}

static inline void DestroyRange(int *, int *)
{
}

#define FREE_VECTOR(v)                                                                                                 \
    if (&(v)) {                                                                                                        \
        DestroyRange((v).first, (v).last);                                                                             \
        if (&(v)) {                                                                                                    \
            if ((v).first)                                                                                             \
                Mem_Free((v).first);                                                                                   \
        }                                                                                                              \
    }

void BgField_Dtor(void *o, int flags)
{
    if ((DtorObj *)o) {
        BgField_Unload((DtorObj *)o);
        Field_ReleaseMapPak((DtorObj *)o);
        if (((DtorObj *)o)->cells) {
            __vec_delete(((DtorObj *)o)->cells, -1, 0x6C0, (void *)FieldModelSlot_Dtor, 1, 0);
            ((DtorObj *)o)->cells = 0;
        }
        g_BgField = 0;
        FREE_VECTOR(((DtorObj *)o)->soundBanks);
        FREE_VECTOR(((DtorObj *)o)->items);
        FREE_VECTOR(((DtorObj *)o)->blocks);
        FREE_VECTOR(((DtorObj *)o)->frontModels);
        FREE_VECTOR(((DtorObj *)o)->mainModels);
        __vec_delete(((DtorObj *)o)->slots, 5, 8, (void *)PaletteList_Dtor, 0, 0);
        if (flags & 1)
            Mem_Free((DtorObj *)o);
    }
}

void BgField_Create(void)
{
    BgField_CreateInstance();
}

void BgField_Destroy(void)
{
    BgField_DestroyInstance();
}

void BgField_Close(void)
{
    int r0 = BgField_Get();
    if (!(r0 == 0)) {
        BgField_Unload((void *)r0);
    }
    FieldUi_Disable(0x1);
}

void BgField_RequestMapPak(int a)
{
    void *p = (void *)BgField_Get();
    if (p)
        Field_RequestMapPak(p, a);
}

void BgField_ReleaseMapPak(void)
{
    void *p = (void *)BgField_Get();
    if (p)
        Field_ReleaseMapPak(p);
}

void BgField_Open(int a)
{
    void *p = (void *)BgField_Get();
    if (p)
        BgField_Load((BgFieldView *)p, a);
}

int BgField_GetCollision(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((int)bgField->collision);
}

int BgField_GetShadowCollision(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((int)bgField->shadowCollision);
}

int BgField_GetShadowSeen(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((int)bgField->shadowSeen);
}

void *BgField_GetCollisionList(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return bgField->collisionList;
}

int BgField_GetDesign(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((int)bgField->design);
}

int BgField_GetNavigation(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((int)bgField->navigation);
}

int BgField_GetMap(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((int)bgField->map);
}

int BgField_IsDrawStep(void)
{
    if (!Game_IsCatchUpStep())
        return 1;
    return 0;
}

struct Ent {
    int flags;
    char p4[0xC];
    char model[0x230];
    char uvAnim[0x24];
    char colorAnim[8];
    char motion[8];
    char materialAnim[0xC];
    char paletteAnim[0x420];
    int fadeActive;
    char p6A4[0x1C];
};

struct Dir {
    int n;
    char e[1][0x30];
    char pad[0x37D8];
};

struct F {
    bool b;

    F() : b(false) {}
};

struct D2 : Dir {
    D2() { FieldDirectory_Ctor((FieldDirectory *)this); }

    ~D2() { FieldDirectory_Dtor((FieldDirectory *)this, 2); }
};

struct Vec {
    int *begin, *end, *cap;

    unsigned size() const { return end - begin; }

    static void D1(int *a, int *b, const F &) {}

    static void D2(int *a, int *b, const F &, const F &) {}

    static void D0(int *a, int *b, const F &) { D1(a, b, F()); }

    static void Clr2(Vec *a, Vec *b)
    {
        int *x = a->begin, *y = b->begin;
        D0(x, a->end, F());
        a->end = x;
        D0(y, b->end, F());
        b->end = y;
    }

    static int *E(int *a, int *b)
    {
        D0(a, b, F());
        return a;
    }

    void clear()
    {
        D2(begin, end, F(), F());
        end = begin;
    }
};

struct UnloadObj {
    int id, flags;
    Ent *models;
    DungeonMap *map;
    PartCollision *partCollisions;
    void *collision, *shadowCollision, *shadowSeen;
    char collisionList[0x60];
    void *design, *navigation;
    char p88[0x18];
    void *lightBox;
    char pA4[0x6C];
    PaletteList palettes[5];
    Vec mainModels, frontModels, partList, animPartList, soundBanks;
    int paletteFrom, paletteTo, paletteTime, paletteDuration;
    char paletteFadeActive;
    char p185[0x1B];
    int modelCount;
};

void BgField_Unload(void *o)
{
    if (((UnloadObj *)o)->id == -1)
        return;
    for (int i = 0; i < 5; i++)
        PaletteList_Clear(&((UnloadObj *)o)->palettes[i]);
    ((UnloadObj *)o)->paletteFrom = -1;
    ((UnloadObj *)o)->paletteTo = -1;
    ((UnloadObj *)o)->paletteTime = 0;
    ((UnloadObj *)o)->paletteDuration = 0;
    ((UnloadObj *)o)->paletteFadeActive = 0;
    BgField_ClearParts((BgFieldView *)((UnloadObj *)o));
    if (((UnloadObj *)o)->partCollisions) {
        for (int i = 0; i < ((UnloadObj *)o)->modelCount; i++) {
            if (((UnloadObj *)o)->partCollisions[i].collision)
                Collision_Delete((Collision *)(((UnloadObj *)o)->partCollisions[i].collision));
            if (((UnloadObj *)o)->partCollisions[i].data)
                CollisionData_Free(((UnloadObj *)o)->partCollisions[i].data);
        }
        __vec_delete(((UnloadObj *)o)->partCollisions, -1, 0xC, 0, 1, 0);
        ((UnloadObj *)o)->partCollisions = 0;
    }
    if (((UnloadObj *)o)->shadowCollision) {
        CollisionData_Free(((UnloadObj *)o)->shadowCollision);
        ((UnloadObj *)o)->shadowCollision = 0;
    }
    if (((UnloadObj *)o)->shadowSeen) {
        CollisionData_DeleteSeenFlags(((UnloadObj *)o)->shadowSeen);
        ((UnloadObj *)o)->shadowSeen = 0;
    }
    if (((UnloadObj *)o)->soundBanks.size()) {
        for (int *p = ((UnloadObj *)o)->soundBanks.begin, *e = ((UnloadObj *)o)->soundBanks.end; p != e; ++p)
            Sound_FreeBank((Sound *)g_Sound, *p);
        ((UnloadObj *)o)->soundBanks.clear();
    }
    if (((UnloadObj *)o)->lightBox) {
        File_Free(((UnloadObj *)o)->lightBox);
        ((UnloadObj *)o)->lightBox = 0;
    }
    CollisionGroup_Clear((CollisionGroup *)(((UnloadObj *)o)->collisionList));
    if (((UnloadObj *)o)->navigation) {
        NavGrid_Free((int)(((UnloadObj *)o)->navigation));
        ((UnloadObj *)o)->navigation = 0;
    }
    if (((UnloadObj *)o)->map) {
        int n = DesignData_GetModelCount((DesignData *)(((UnloadObj *)o)->map->design));
        if (n > 0 && ((UnloadObj *)o)->map->models)
            for (int i = 0; i < n; i++)
                FieldModel_Delete((FieldModel *)(((UnloadObj *)o)->map->models[i]));
        if (((UnloadObj *)o)->map->models) {
            Mem_FreeHeap3(((UnloadObj *)o)->map->models);
            ((UnloadObj *)o)->map->models = 0;
        }
        File_Free(((UnloadObj *)o)->map);
        ((UnloadObj *)o)->map = 0;
    }
    if (((UnloadObj *)o)->design) {
        DesignData_Free(((UnloadObj *)o)->design);
        ((UnloadObj *)o)->design = 0;
    }
    if (((UnloadObj *)o)->collision) {
        CollisionData_Free(((UnloadObj *)o)->collision);
        ((UnloadObj *)o)->collision = 0;
    }
    {
        int *a = ((UnloadObj *)o)->mainModels.begin, *b = ((UnloadObj *)o)->frontModels.begin;
        ((UnloadObj *)o)->mainModels.end = Vec::E(a, ((UnloadObj *)o)->mainModels.end);
        ((UnloadObj *)o)->frontModels.end = Vec::E(b, ((UnloadObj *)o)->frontModels.end);
    }
    for (int i = 0; i < 5; i++) {
        Ent *entry = &((UnloadObj *)o)->models[i];
        if (entry) {
            ColorAnim_Unload((ColorAnim *)entry->colorAnim);
            Motion_Release((Motion *)entry->motion);
            MaterialAnim_Release((MaterialAnim *)entry->materialAnim);
            UvAnimData_Release((UvAnimData *)entry->uvAnim);
            PaletteAnim_Clear((PaletteAnim *)entry->paletteAnim);
            Model_Unload((Model *)entry->model);
            Model_Reset(entry->model);
            Model_ClearMotions((Model *)entry->model);
            entry->fadeActive = 0;
            entry->flags = 0;
        }
    }
    {
        D2 dir;
        if (FieldDirectory_Find(((UnloadObj *)o)->id, (FieldDirectory *)&dir)) {
            for (int i = 0; i < dir.n; i++) {
                char *name = dir.e[i];
                char *ext = Path_GetExt(name);
                if (ext) {
                    if (!strcmp(ext, D_08A1FE54) && strstr(name, D_08A1FE24)) {
                        int id = BustTex_FindIdByPath(name);
                        if (id >= 0)
                            TexBank_Free(id);
                    } else if (!strcmp(ext, D_08A1FE54) && strstr(name, D_08A1FE34)) {
                        int id = DungeonIcon_FindIdByPath(name);
                        if (id >= 0)
                            TexBank_Free(id);
                    }
                }
            }
        }
        ((UnloadObj *)o)->id = -1;
        ((UnloadObj *)o)->flags = 0;
    }
}
