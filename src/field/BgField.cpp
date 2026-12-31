#include "game/ref.h"
#include "game/addr.h"
#include "game/bg_field.h"
#include "game/actor.h"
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
#include "game/dungeon_map_funcs.h"
#include "game/field_directory.h"
#include "game/field_directory_funcs.h"
#include "game/field_funcs.h"
#include "game/field_model.h"
#include "game/field_model_funcs.h"
#include "game/field_model_slot_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/field_wave.h"
#include "game/file_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/game_flags.h"
#include "game/game_funcs.h"
#include "game/libc_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/model.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/pak_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/palette_list.h"
#include "game/palette_list_funcs.h"
#include "game/part_collision.h"
#include "game/part_collision_funcs.h"
#include "game/path_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"
#include "game/save.h"
#include "game/screen_filter.h"
#include "game/screen_filter_funcs.h"
#include "game/sound_bank_globals.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_vars.h"
#include "game/tex_bank_funcs.h"
#include "game/treasure_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/var_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/force_inline.h"
#include "game/render_queue.h"
#include "game/field_scene.h"
#include "game/sound.h"

extern "C" {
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

Addr BgField_Get(void)
{
    return (Addr)g_BgField;
}

int BgField_IsMapPakReady(Addr a)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void BgField_RequestSubMapPak(FieldMapPack *fieldMapPack, int areaId, int a, int b)
{
    FieldDirectory dir;
    char name[0x80];
    FieldDirectory_Ctor(&dir);
    if (FieldDirectory_Find(areaId, &dir) != 0 && dir.nameCount > 0) {
        Field_MakeSubMapPakName(fieldMapPack, areaId, name, a, b);
        Path_StripExt(name, name);
        Pak_Request(name, 0, -1, 0, 0);
        memset(fieldMapPack->pak, 0, 0x40);
        memcpy(fieldMapPack->pak, name, 0x40);
    }
    FieldDirectory_Dtor(&dir, 2);
}

void BgField_ReleaseSubMapPak(FieldMapPack *fieldMapPack)
{
    FieldDirectory dir;
    char path[0x80];
    FieldDirectory_Ctor(&dir);
    if (FieldDirectory_Find(g_GameState.area, &dir) != 0 && dir.nameCount > 0 && strlen(fieldMapPack->pak) != 0) {
        sprintf(path, "%s.pak", fieldMapPack->pak);
        Pak_ReleaseByName((Addr)path);
        Pak_Release((Addr)path);
        memset(fieldMapPack->pak, 0, 0x40);
    }
    FieldDirectory_Dtor(&dir, 2);
}

int BgField_IsSubMapPakReady(Addr a)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void BgField_LoadTextures(Addr a, int areaId)
{
    FieldDirectory dir;
    int i;
    FieldDirectory_Ctor(&dir);
    if (FieldDirectory_Find(areaId, &dir) != 0 && dir.nameCount > 0) {
        for (i = 0; i < dir.nameCount; i++) {
            char *name = dir.names[i];
            char *ext = Path_GetExt(name);
            int id;
            if (strstr(name, "interface/cmn") != 0) {
                id = BustTex_FindIdByPath(name);
                if (id >= 0)
                    TexBank_Load(name, id, 0);
                // Original bug: tests the extension instead of the name, so all other textures get here.
            } else if (strstr(ext, "interface/dungeon") == 0) {
                id = DungeonIcon_FindIdByPath(name);
                if (id >= 0)
                    TexBank_Load(name, id, 0);
            }
        }
    }
    FieldDirectory_Dtor(&dir, 2);
}

void BgField_ReleaseResources(int *bgField)
{
    FieldDirectory dir;
    int i;
    FieldDirectory_Ctor(&dir);
    if (FieldDirectory_Find(*bgField, &dir) != 0 && dir.nameCount > 0) {
        for (i = 0; i < dir.nameCount; i++) {
            char *name = dir.names[i];
            char *ext = Path_GetExt(name);
            int id;
            if (strcmp(ext, "mob") == 0) {
                Actor_FindByName("servant");
            } else if (strcmp(ext, "txb") == 0 && strstr(name, "interface/cmn") != 0) {
                id = BustTex_FindIdByPath(name);
                if (id >= 0)
                    TexBank_Free(id);
            } else if (strcmp(ext, "txb") == 0 && strstr(name, "interface/dungeon") != 0) {
                id = DungeonIcon_FindIdByPath(name);
                if (id >= 0)
                    TexBank_Free(id);
            }
        }
    }
    FieldDirectory_Dtor(&dir, 2);
}

void BgField_Update(BgField *bgField)
{
    if (((struct DungeonMap *)bgField->map)) {
        struct Vec3WA pos;
        void *actor = Actor_FindByKind(g_Camera->actorKind);
        int count, i;
        if (actor) {
            Actor_GetPos((Actor *)actor, &pos);
        } else {
            struct Vec3WA tmp;
            struct Vec3WA *pt = &tmp;
            tmp.x = g_Camera->target.x;
            tmp.y = g_Camera->target.y;
            tmp.z = g_Camera->target.z;
            pos = tmp;
        }
        BgField_CollectParts(bgField, &pos, 4.0f);
        count = DesignData_GetModelCount((DesignData *)(((struct DungeonMap *)bgField->map)->design));
        for (i = 0; i < count; i++) {
            struct FieldModel *model = ((REF(struct FieldModel) *)((struct DungeonMap *)bgField->map)->models)[i];
            if (model && (model->flags & FIELD_MODEL_MATERIAL_ANIM)) {
                Model_UpdateMaterialAnim((Model *)model->models);
            }
        }
    }
    FieldObj_UpdateIfRunning();
    if (((int)bgField->flags) & BG_FIELD_HAS_MAP) {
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
    if (!(bgField->flags & BG_FIELD_HAS_MAP))
        BgField_DrawModels(bgField);
    else if (g_GameState.flags & GAME_DUNGEON)
        BgField_DrawDungeon(bgField);
    else
        BgField_DrawModels(bgField);
}

struct BgFieldResetView {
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

void BgField_ResetState(void *bgFieldArg)
{
    BgFieldResetView *bgField = (BgFieldResetView *)bgFieldArg;
    bgField->lightOn = 1;
    bgField->lightDirection = Pos3W(0.0f, 0.93969297f, 0.34202f);
    bgField->lightPosition = Pos3W(0.0f, 0.0f, 0.0f);
    bgField->shadowColor = 0x80FFFFFF;
    bgField->fogEnabled = 0;
    bgField->fogNear = 0.0f;
    bgField->fogFar = 1000.0f;
    bgField->fogColor = 0;
    bgField->waveOn = 0;
    bgField->waveAmplitude = 0.0f;
    bgField->dungeonAnimStep = 0;
    bgField->waveSpeed = 0.0f;
    bgField->waveColor = 0;
    CollisionGroup_Init((CollisionGroup *)bgField->sub);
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
    int r1 = Field_HasFlag(FIELD_MAP_HIDDEN);
    if (r1 != 0) {
        return;
    }
    BgField_DrawAnimatedParts(0);
}

void BgField_DrawOpaquePass(BgField *bgField)
{
    if (!CharaRes_AllReady())
        return;
    if (!bgField->map)
        return;
    if (Field_HasFlag(FIELD_MAP_HIDDEN))
        return;
    Vec3WA pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    Actor *actor = (Actor *)Actor_FindByKind(g_Camera->actorKind);
    if (actor)
        pos = actor->prevPosition;
    else {
        Vec3WA tmp;
        Vec3WA *pt = &tmp;
        tmp.x = g_Camera->target.x;
        tmp.y = g_Camera->target.y;
        tmp.z = g_Camera->target.z;
        pos = tmp;
    }
    if (BgField_IsDrawStep())
        BgField_DrawOpaquePartList(bgField, &pos);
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
        screenFilter->enabled = info.filterOn;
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
    cmd->op = QUEUE_FOG;
    cmd->a = a;
    cmd->x = x;
    cmd->y = y;
    *g_RenderQueue += 0x10;
    *(int *)*g_RenderQueue = 0;
}

void BgField_ApplyFog(BgField *bgField)
{
    RenderQueue_Select(RENDER_QUEUE_OVERLAY);
    Put(bgField);
    RenderQueue_Select(RENDER_QUEUE_MAIN);
    Put(bgField);
    RenderQueue_Flush();
}

void BgField_SetVisible(BgField *bgField, int visible)
{
    int flags;
    int nextFlags;
    int index;

    index = 0;
    do {
        if (visible != 0) {
            BgField_ShowModel(bgField, index);
        } else {
            BgField_HideModel(bgField, index);
        }
        index += 1;
    } while (index < 5);
    flags = bgField->flags;
    if (visible != 0) {
        nextFlags = flags & ~BG_FIELD_HIDDEN;
    } else {
        nextFlags = flags | BG_FIELD_HIDDEN;
    }
    bgField->flags = nextFlags;
}

int BgField_IsHidden(BgField *bgField)
{
    return ((bgField->flags & BG_FIELD_HIDDEN) != 0);
}

void BgField_SetTrapEnterSub(BgField *bgField, int sub)
{
    bgField->trapEnterSub = sub;
}

void BgField_SetTrapLeaveSub(BgField *bgField, int sub)
{
    bgField->trapLeaveSub = sub;
}

void BgField_SetTrapsEnabled(BgField *bgField, int enabled)
{
    if (!((enabled & 0xFF) == 0)) {
        bgField->flags = (bgField->flags | BG_FIELD_TRAPS_ENABLED);
        return;
    }
    bgField->flags = (bgField->flags & ~BG_FIELD_TRAPS_ENABLED);
}

struct CtorObj {
    int id, flags;
    REF(BgFieldModel) entries;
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
    BgField_ReserveParts((Addr)((CtorObj *)bgField));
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
    REF(T) first;
    REF(T) last;
    REF(T) limit;
};

struct DtorObj {
    char pad0[8];
    REF(void) cells;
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

void BgField_Dtor(void *bgField, int flags)
{
    if ((DtorObj *)bgField) {
        BgField_Unload((DtorObj *)bgField);
        Field_ReleaseMapPak((DtorObj *)bgField);
        if (((BgField *)bgField)->models) {
            __vec_delete(((BgField *)bgField)->models, -1, 0x6C0, (void *)FieldModelSlot_Dtor, 1, 0);
            ((BgField *)bgField)->models = 0;
        }
        g_BgField = 0;
        FREE_VECTOR(((DtorObj *)bgField)->soundBanks);
        FREE_VECTOR(((DtorObj *)bgField)->items);
        FREE_VECTOR(((DtorObj *)bgField)->blocks);
        FREE_VECTOR(((DtorObj *)bgField)->frontModels);
        FREE_VECTOR(((DtorObj *)bgField)->mainModels);
        __vec_delete(((BgField *)bgField)->palettes, 5, 8, (void *)PaletteList_Dtor, 0, 0);
        if (flags & 1)
            Mem_Free((DtorObj *)bgField);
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
    Addr r0 = BgField_Get();
    if (!(r0 == 0)) {
        BgField_Unload((void *)r0);
    }
    FieldUi_Disable(0x1);
}

void BgField_RequestMapPak(int areaId)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        Field_RequestMapPak(bgField, areaId);
}

void BgField_ReleaseMapPak(void)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        Field_ReleaseMapPak(bgField);
}

void BgField_Open(int areaId)
{
    void *bgField = (void *)BgField_Get();
    if (bgField)
        BgField_Load((BgFieldView *)bgField, areaId);
}

Addr BgField_GetCollision(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((Addr)bgField->collision);
}

Addr BgField_GetShadowCollision(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((Addr)bgField->shadowCollision);
}

Addr BgField_GetShadowSeen(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((Addr)bgField->shadowSeen);
}

void *BgField_GetCollisionList(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return bgField->collisionList;
}

Addr BgField_GetDesign(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((Addr)bgField->design);
}

Addr BgField_GetNavigation(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((Addr)bgField->navigation);
}

Addr BgField_GetMap(void)
{
    BgField *bgField = (BgField *)BgField_Get();
    if (!bgField)
        return 0;
    return ((Addr)bgField->map);
}

int BgField_IsDrawStep(void)
{
    if (!Game_IsCatchUpStep())
        return 1;
    return 0;
}

struct F {
    bool b;

    F() : b(false) {}
};

struct D2 : FieldDirectory {
    D2() { FieldDirectory_Ctor(this); }

    ~D2() { FieldDirectory_Dtor(this, 2); }
};

struct Vec {
    REF(int) begin;
    REF(int) end;
    REF(int) cap;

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
    REF(BgFieldModel) models;
    REF(DungeonMap) map;
    REF(PartCollision) partCollisions;
    REF(void) collision;
    REF(void) shadowCollision;
    REF(void) shadowSeen;
    char collisionList[0x60];
    REF(void) design;
    REF(void) navigation;
    char p88[0x18];
    REF(void) lightBox;
    char pA4[0x6C];
    PaletteList palettes[5];
    Vec mainModels, frontModels, partList, animPartList, soundBanks;
    int paletteFrom, paletteTo, paletteTime, paletteDuration;
    char paletteFadeActive;
    char p185[0x1B];
    int modelCount;
};

FORCE_INLINE void FreeTexture(char *name, char *ext)
{
    if (!strcmp(ext, "txb") && strstr(name, "interface/cmn")) {
        int id = BustTex_FindIdByPath(name);
        if (id >= 0)
            TexBank_Free(id);
    } else if (!strcmp(ext, "txb") && strstr(name, "interface/dungeon")) {
        int id = DungeonIcon_FindIdByPath(name);
        if (id >= 0)
            TexBank_Free(id);
    }
}

FORCE_INLINE void UnloadModel(BgFieldModel *entry)
{
    if (entry) {
        ColorAnim_Unload((ColorAnim *)&entry->colorAnim);
        Motion_Release((Motion *)&entry->motion);
        MaterialAnim_Release((MaterialAnim *)entry->materialAnim);
        UvAnimData_Release((UvAnimData *)entry->uvAnim);
        PaletteAnim_Clear(&entry->paletteAnim);
        Model_Unload(&entry->model);
        Model_Reset(&entry->model);
        Model_ClearMotions(&entry->model);
        entry->fadeActive = 0;
        entry->flags = 0;
    }
}

FORCE_INLINE void UnloadMap(UnloadObj *bgField)
{
    if (bgField->map) {
        int n = DesignData_GetModelCount((DesignData *)(bgField->map->design));
        if (n > 0 && bgField->map->models)
            for (int i = 0; i < n; i++)
                FieldModel_Delete((FieldModel *)(bgField->map->models[i]));
        if (bgField->map->models) {
            Mem_FreeHeap3(bgField->map->models);
            bgField->map->models = 0;
        }
        File_Free(bgField->map);
        bgField->map = 0;
    }
}

FORCE_INLINE void UnloadPartCollisions(UnloadObj *bgField)
{
    if (bgField->partCollisions) {
        for (int i = 0; i < bgField->modelCount; i++) {
            if (bgField->partCollisions[i].collision)
                Collision_Delete((Collision *)(bgField->partCollisions[i].collision));
            if (bgField->partCollisions[i].data)
                CollisionData_Free(bgField->partCollisions[i].data);
        }
        __vec_delete(bgField->partCollisions, -1, 0xC, 0, 1, 0);
        bgField->partCollisions = 0;
    }
}

FORCE_INLINE void FreeSoundBanks(UnloadObj *bgField)
{
    if (bgField->soundBanks.size()) {
        for (int *p = bgField->soundBanks.begin, *e = bgField->soundBanks.end; p != e; ++p)
            Sound_FreeBank((Sound *)g_Sound, *p);
        bgField->soundBanks.clear();
    }
}

FORCE_INLINE void ClearPalettes(UnloadObj *bgField)
{
    for (int i = 0; i < 5; i++)
        PaletteList_Clear(&bgField->palettes[i]);
    bgField->paletteFrom = -1;
    bgField->paletteTo = -1;
    bgField->paletteTime = 0;
    bgField->paletteDuration = 0;
    bgField->paletteFadeActive = 0;
}

FORCE_INLINE void UnloadShadow(UnloadObj *bgField)
{
    if (bgField->shadowCollision) {
        CollisionData_Free(bgField->shadowCollision);
        bgField->shadowCollision = 0;
    }
    if (bgField->shadowSeen) {
        CollisionData_DeleteSeenFlags(bgField->shadowSeen);
        bgField->shadowSeen = 0;
    }
}

FORCE_INLINE void FreeTextures(UnloadObj *bgField, D2 &dir)
{
    if (FieldDirectory_Find(bgField->id, &dir)) {
        for (int i = 0; i < dir.fileCount; i++) {
            char *name = dir.entries[i];
            char *ext = Path_GetExt(name);
            if (ext) {
                FreeTexture(name, ext);
            }
        }
    }
}

void BgField_Unload(void *bgField)
{
    if (((UnloadObj *)bgField)->id == -1)
        return;
    ClearPalettes((UnloadObj *)bgField);
    BgField_ClearParts((BgFieldView *)((UnloadObj *)bgField));
    UnloadPartCollisions((UnloadObj *)bgField);
    UnloadShadow((UnloadObj *)bgField);
    FreeSoundBanks((UnloadObj *)bgField);
    if (((UnloadObj *)bgField)->lightBox) {
        File_Free(((UnloadObj *)bgField)->lightBox);
        ((UnloadObj *)bgField)->lightBox = 0;
    }
    CollisionGroup_Clear((CollisionGroup *)(((UnloadObj *)bgField)->collisionList));
    if (((UnloadObj *)bgField)->navigation) {
        NavGrid_Free((Addr)(((UnloadObj *)bgField)->navigation));
        ((UnloadObj *)bgField)->navigation = 0;
    }
    UnloadMap((UnloadObj *)bgField);
    if (((UnloadObj *)bgField)->design) {
        DesignData_Free(((UnloadObj *)bgField)->design);
        ((UnloadObj *)bgField)->design = 0;
    }
    if (((UnloadObj *)bgField)->collision) {
        CollisionData_Free(((UnloadObj *)bgField)->collision);
        ((UnloadObj *)bgField)->collision = 0;
    }
    {
        int *a = ((UnloadObj *)bgField)->mainModels.begin, *b = ((UnloadObj *)bgField)->frontModels.begin;
        ((UnloadObj *)bgField)->mainModels.end = Vec::E(a, ((UnloadObj *)bgField)->mainModels.end);
        ((UnloadObj *)bgField)->frontModels.end = Vec::E(b, ((UnloadObj *)bgField)->frontModels.end);
    }
    for (int i = 0; i < 5; i++) {
        BgFieldModel *entry = &((UnloadObj *)bgField)->models[i];
        UnloadModel(entry);
    }
    {
        D2 dir;
        FreeTextures((UnloadObj *)bgField, dir);
        ((UnloadObj *)bgField)->id = -1;
        ((UnloadObj *)bgField)->flags = 0;
    }
}

struct TrueType {};

template <class T> inline const T &Max(const T &a, const T &b)
{
    return a < b ? b : a;
}

template <class T> inline void Construct(T *p, const T &x)
{
    if (p)
        *p = x;
}

template <class T> inline T *Copy(const T *first, const T *last, T *out)
{
    if (last == first)
        return out;
    unsigned n = (char *)last - (char *)first;
    return (T *)((char *)memmove(out, first, n) + n);
}

template <class T> inline T *FillN(T *p, unsigned n, const T &x)
{
    for (; n > 0; --n, ++p)
        *p = x;
    return p;
}

template <class T> struct LoadVector {
    REF(T) start;
    REF(T) finish;
    REF(T) eos;

    unsigned size() const { return finish - start; }

    static void Put(T *p)
    {
        if (p)
            Mem_Free(p);
    }

    static T *Get(unsigned n) { return n ? (T *)Mem_New(n * sizeof(T)) : 0; }

    void Destroy(T *a, T *b, const TrueType &) {}

    void Set(T *a, T *b, T *c)
    {
        start = a;
        finish = b;
        eos = c;
    }

    void Clear()
    {
        Destroy(start, finish, TrueType());
        Put(start);
    }

    void Overflow(T *pos, const T &x, const TrueType &, const unsigned &fill)
    {
        const unsigned old = size();
        const unsigned len = old + Max(old, fill);
        T *s = Get(len);
        T *f = Copy<T>(start, pos, s);
        f = FillN(f, fill, x);
        Clear();
        Set(s, f, s + len);
    }

    void push_back(const T &x)
    {
        if (finish != eos) {
            Construct<T>(finish, x);
            ++finish;
        } else
            Overflow(finish, x, TrueType(), 1u);
    }
};

struct BgFieldView {
    int id, flags;
    REF(BgFieldModel) models;
    REF(DungeonMap) map;
    REF(void) partCollisions;
    REF(void) collision;
    REF(void) shadowCollision;
    REF(void) shadowSeen;
    char collisionList[0x60];
    REF(void) design;
    REF(void) navigation;
    char p88[0x18];
    REF(void) lightBox;
    char pA4[0x50];
    int waveColor, waveFlash;
    float waveFade, waveSteps;
    char p104[0x34];
    LoadVector<REF(BgFieldModel)> mainModels, frontModels;
    char p150[0x18];
    LoadVector<int> soundBanks;
    char p174[0x28];
    int baseAmbient;
};

FORCE_INLINE void LoadMotion(BgFieldView *bgField, char *file, int modelCount)
{
    BgFieldModel *model = &bgField->models[modelCount - 1];
    Motion_LoadFile((Motion *)&model->motion, file);
    model->motionId = 0;
    Model_AddMotion(&model->model, (Motion *)&model->motion);
    Model_PlayMotion(&model->model, 0, 0, 1, 0, 0.0f);
}

FORCE_INLINE void LoadUvAnim(BgFieldView *bgField, char *file, int modelCount)
{
    BgFieldModel *model = &bgField->models[modelCount - 1];
    UvAnimData_LoadFile((UvAnimData *)model->uvAnim, file);
    Model_SetUvAnim(&model->model, (int *)model->uvAnim);
}

FORCE_INLINE void LoadMaterialAnim(BgFieldView *bgField, char *file, int modelCount)
{
    BgFieldModel *model = &bgField->models[modelCount - 1];
    MaterialAnim_LoadFile((MaterialAnim *)model->materialAnim, file);
    Model_SetMaterialAnim(&model->model, (MaterialAnim *)model->materialAnim);
}

FORCE_INLINE void LoadColorAnim(BgFieldView *bgField, char *file, int modelCount)
{
    BgFieldModel *model = &bgField->models[modelCount - 1];
    ColorAnim_Load((ColorAnim *)&model->colorAnim, file);
    Model_SetColorAnim(&model->model, (Addr)(&model->colorAnim));
}

FORCE_INLINE void LoadFieldModel(BgFieldView *bgField, char *file, int modelCount)
{
    BgFieldModel *models = &bgField->models[modelCount];
    if (modelCount == 0)
        Model_Load((unsigned int *)(&models->model), (UAddr)file, MODEL_OWN_TEXTURES | MODEL_ONE_LIST_FIELD, 0);
    else
        Model_Load((unsigned int *)(&models->model), (UAddr)file, MODEL_OWN_TEXTURES, 0);
    Model_SetScale(&models->model, 0.1f);
    models->flags |= BG_MODEL_SHOWN;
    models->color = models->model.color;
}

FORCE_INLINE void LoadCollision(BgFieldView *bgField, char *name, char *file)
{
    if (strstr(name, "bg_shadow")) {
        bgField->shadowCollision = CollisionData_Load(file, 0);
        bgField->shadowSeen = CollisionData_NewSeenFlags((DesignData *)bgField->shadowCollision);
    } else {
        bgField->collision = CollisionData_Load(file, 0);
        CollisionGroup_Init((CollisionGroup *)bgField->collisionList);
        CollisionGroup_Add((Addr)bgField->collision, bgField->collisionList, 1, 0);
    }
}

FORCE_INLINE void LoadMap(BgFieldView *bgField, char *file)
{
    bgField->map = (DungeonMap *)DungeonMap_Load(file);
    bgField->map->design = bgField->design;
    if (Field_HasFlag(FIELD_WITHOUT_FLOORS))
        bgField->map->flags &= ~2;
    else
        bgField->map->flags |= 2;
    bgField->flags |= BG_FIELD_HAS_MAP;
}

FORCE_INLINE void LoadTexture(char *name)
{
    if (strstr(name, "interface/cmn")) {
        int load = 1;
        int tex = BustTex_FindIdByPath(name);
        if (tex == 0x50 || tex == 0x51 || tex == 0x52 || tex == 0x58) {
            int idx = BustTex_FindVariantByPath(name);
            int var = -1;
            switch (tex) {
            case 0x50:
                var = Var_Get(VAR_RIN_COSTUME);
                break;
            case 0x51:
                var = Var_Get(VAR_RANI_COSTUME);
                break;
            case 0x52:
                var = Var_Get(VAR_SHINJI_COSTUME);
                break;
            case 0x58:
                var = Var_Get(VAR_LEO_COSTUME);
                break;
            }
            if (idx != var)
                load = 0;
        }
        if (tex >= 0 && load)
            TexBank_Load(name, tex, 0);
    } else if (strstr(name, "interface/dungeon")) {
        int tex = DungeonIcon_FindIdByPath(name);
        if (tex >= 0)
            TexBank_Load(name, tex, 0);
    }
}

FORCE_INLINE void LoadSoundBankFile(BgFieldView *bgField, char *name, int &i)
{
    for (i = 0; i < SOUND_BANK_COUNT; i++) {
        if (!strcmp(g_SoundBankFiles[i], name)) {
            Sound_LoadBank((Sound *)g_Sound, i);
            bgField->soundBanks.push_back(i);
        }
    }
}

FORCE_INLINE void LoadBin(BgFieldView *bgField, char *name, char *file, int id, char (&path)[0x100])
{
    if (strstr(name, "treasure")) {
        memset(path, 0, 0xFF);
        sprintf(path, "cmn/treasure_%03d.bin", id);
        Treasure_Load((Addr)path);
    } else if (strstr(name, "lightbox")) {
        bgField->lightBox = 0;
        bgField->lightBox = File_Load(file, 0, 0, -1, 0, 0);
    }
}

FORCE_INLINE void ResetWave(BgFieldView *bgField)
{
    bgField->waveColor = bgField->baseAmbient = 0xFF9B9B9B;
    bgField->waveSteps = bgField->waveFade = 1.0f;
    bgField->waveFlash = 0;
}

void BgField_Load(BgFieldView *bgField, int id)
{
    FieldDirectory dir;
    FieldDirectory_Ctor(&dir);
    char path[0x100], base[0x100], file[0x100];
    int i;
    sprintf(path, "field_new/%03d/0000.dat", id);
    Path_GetDir(path, base);
    bgField->id = id;
    BgField_ResetState(bgField);
    if (FieldDirectory_Find(id, &dir)) {
        int modelCount = 0, uvCount = 0, motionCount = 0, materialCount = 0, colorCount = 0;
        int maxCount = 5;
        for (i = 0; i < dir.fileCount; i++) {
            char *name = dir.entries[i];
            char *ext = Path_GetExt(name);
            if (ext) {
                memset(file, 0, 0xFF);
                sprintf(file, "%s/%s", base, name);
                if (!strcmp(ext, "des")) {
                    bgField->design = DesignData_Load(file);
                    BgField_AddAreaShapes((BgField *)bgField);
                } else if (!strcmp(ext, "fld")) {
                    LoadCollision(bgField, name, file);
                } else if (!strcmp(ext, "fdw")) {
                    LoadMap(bgField, file);
                } else if (!strcmp(ext, "nav")) {
                    bgField->navigation = NavGrid_Load(file);
                } else if (!strcmp(ext, "Im") && strstr(name, "bg")) {
                    // Original bug: <= lets a sixth file through, but there are only 5 models.
                    if (modelCount <= maxCount) {
                        LoadFieldModel(bgField, file, modelCount);
                        modelCount++;
                    }
                } else if (!strcmp(ext, "Imm") && strstr(name, "bg")) {
                    if (motionCount <= maxCount) {
                        LoadMotion(bgField, file, modelCount);
                        motionCount++;
                    }
                } else if (!strcmp(ext, "Imta") && strstr(name, "bg")) {
                    if (uvCount <= maxCount) {
                        LoadUvAnim(bgField, file, modelCount);
                        uvCount++;
                    }
                } else if (!strcmp(ext, "Impt") && strstr(name, "bg")) {
                    if (materialCount <= maxCount) {
                        LoadMaterialAnim(bgField, file, modelCount);
                        materialCount++;
                    }
                } else if (!strcmp(ext, "Imma") && strstr(name, "bg")) {
                    if (colorCount <= maxCount) {
                        LoadColorAnim(bgField, file, modelCount);
                        colorCount++;
                    }
                } else if (!strcmp(ext, "bin")) {
                    char path[0x100];
                    LoadBin(bgField, name, file, id, path);
                } else if (!strcmp(ext, "phd") || !strcmp(ext, "pbd")) {
                    LoadSoundBankFile(bgField, name, i);
                } else if (!strcmp(ext, "txb")) {
                    LoadTexture(name);
                }
            } else if (strstr(name, "sound") && strstr(name, "se")) {
                for (int j = 0; j < SOUND_BANK_COUNT; j++) {
                    if (!strcmp(g_SoundBankFiles[j], name) && j >= 0) {
                        Sound_LoadBank((Sound *)g_Sound, j);
                        bgField->soundBanks.push_back(j);
                        break;
                    }
                }
            }
        }
    }
    BgField_ApplyParam((BgField *)bgField, id);
    if ((bgField->flags & BG_FIELD_HAS_MAP) && bgField->map)
        BgField_LoadParts((BgField *)bgField, base, id);
    for (i = 0; i < 5; i++) {
        switch (id) {
        case 0x3B:
            if (i == 3 || i == 4)
                bgField->frontModels.push_back(&bgField->models[i]);
            else
                bgField->mainModels.push_back(&bgField->models[i]);
            break;
        case 0x3C:
            if (i == 1)
                bgField->frontModels.push_back(&bgField->models[i]);
            else
                bgField->mainModels.push_back(&bgField->models[i]);
            break;
        default:
            bgField->mainModels.push_back(&bgField->models[i]);
            break;
        }
    }
    ResetWave(bgField);
    FieldDirectory_Dtor(&dir, 2);
}

extern "C" {
void *__vec_new(void *, int, int, void (*)(void *));
}

inline void Setup(Model *model, int v)
{
    model->alpha = v;
    model->flags |= MODEL_ALPHA_SET;
}

void BgField_LoadParts(BgField *bgField, const char *dir, int arg2)
{
    if (!bgField->map)
        return;
    char path[128];
    char base[128];
    REF(const char) keys[3] = {"flor_ES", "secret_flor_link_", "flor_"};
    int count = DesignData_GetModelCount((DesignData *)bgField->map->design);
    if (!count)
        return;
    bgField->modelCount = count;
    bgField->map->models = (REF(void) *)Mem_NewArray(count * 4);
    REF(FieldModel) *models = (REF(FieldModel) *)bgField->map->models;
    for (int i = 0; i < count; i++) {
        char *name = (char *)DesignData_GetModel((DesignData *)bgField->map->design, i);
        int instances = DesignData_GetModelInstances((DesignData *)bgField->map->design, i);
        short flags = DesignData_GetModelFlags((DesignData *)bgField->map->design, i);
        if (instances == 0)
            instances = 1;
        if (*name) {
            Path_StripExt(name, base);
            sprintf(path, "%s/%s.psp.Im", dir, base);
            if (strstr(name, "flor")) {
                int add = 0;
                if (strstr(name, "flor_corner_01")) {
                    flags |= FIELD_MODEL_LOAD_MATERIAL_ANIM;
                    add = FIELD_MODEL_MATERIAL_ANIM;
                }
                models[i] = (FieldModel *)FieldModel_New(
                    path, instances, flags, MODEL_TEXTURES_ONLY | MODEL_ONE_LIST_FIELD, 0.1f);
                Setup(&models[i]->models->model, 0x19);
                Model_EnableClip(&models[i]->models->model);
                models[i]->flags |= add;
                strcpy(models[i]->name, name);
                for (int j = 0; j < 3; j++) {
                    char *match = strstr(name, keys[j]);
                    if (!match)
                        continue;
                    switch (j) {
                    case 0:
                        models[i]->category = 0;
                        break;
                    case 1: {
                        int t = atoi(match + 17);
                        switch (t) {
                        case 0:
                            models[i]->category = 0;
                            break;
                        case 1:
                            models[i]->category = 1;
                            break;
                        case 2:
                            models[i]->category = 2;
                            break;
                        case 3:
                            models[i]->category = 3;
                            break;
                        case 4:
                            models[i]->category = 4;
                            break;
                        }
                        break;
                    }
                    case 2:
                        models[i]->category = atoi(match + 5);
                        break;
                    }
                }
            } else if (strstr(name, "stairs")) {
                models[i] = (FieldModel *)FieldModel_New(path, instances, flags, MODEL_ONE_LIST_FIELD, 0.1f);
                Setup(&models[i]->models->model, 0xFF);
                models[i]->flags |= FIELD_MODEL_ANIMATED_PARTS;
                models[i]->category = 2;
                strcpy(models[i]->name, name);
            } else {
                models[i] = (FieldModel *)FieldModel_New(path, instances, flags, 0, 0.1f);
                strcpy(models[i]->name, name);
            }
            FieldModel *model = models[i];
            if (model)
                strcpy(model->name, base);
        } else {
            models[i] = 0;
        }
    }
    if (bgField->modelCount)
        bgField->partCollisions =
            (PartCollision *)__vec_new(0, bgField->modelCount, 12, (void (*)(void *))PartCollision_Ctor);
    bgField->map->grid = bgField->collision;
    BgField_InitParts(bgField);
    Vec3WA pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    BgField_UpdatePartFades(bgField, &pos, 4.0f);
}
