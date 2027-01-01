#include "game/addr.h"
#include "game/unsized.h"
#include "game/field_map.h"
#include "game/area_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/bg_field_model.h"
#include "game/color_anim_funcs.h"
#include "game/field_directory.h"
#include "game/field_directory_funcs.h"
#include "game/field_map_funcs.h"
#include "game/field_map_globals.h"
#include "game/field_model_slot_funcs.h"
#include "game/field_settings_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/mem_funcs.h"
#include "game/model.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/pak_funcs.h"
#include "game/path_funcs.h"
#include "game/render_task_funcs.h"
#include "game/save.h"
#include "game/screen_fx_funcs.h"
#include "game/script.h"
#include "game/script_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/force_inline.h"

extern "C" {
extern void Model_Reset(void *);
BgFieldModel *__vec_new(void *, int, int, void *(*)(void *));
extern int __vec_delete(Addr, int, int, void *, int, int);
extern char s_pack_field_map_03d[UNSIZED], s_pack_field_map_03d_pak[UNSIZED];
extern const char s_field_new_03d[UNSIZED], s_field_new_03d_1000_dat[UNSIZED], s_field_new_03d_0000_dat[UNSIZED],
    s_fmt_s_s[UNSIZED], s_Im[UNSIZED], s_floor00Shape[UNSIZED], s_Imm[UNSIZED], s_Imta[UNSIZED], s_Impt[UNSIZED],
    s_Imma[UNSIZED], s_bin[UNSIZED], s_ev_hasu_waterShape[UNSIZED], s_ev_hasu_under10Shape[UNSIZED],
    s_ev_water_AShape[UNSIZED], s_ev_water_BShape[UNSIZED], s_ev_hasu_bg01Shape[UNSIZED], s_ev_hasuShape[UNSIZED],
    s_ev_hasu_lightShape[UNSIZED];
}

void *FieldMap_Ctor(FieldMap *map)
{
    map->vtable = &FieldMap_vtable;
    map->models = 0;
    map->script = 0;
    FieldSettings_Ctor(((void *)((char *)map->bgParams)));
    map->fadeLength = -1;
    map->fadeTime = 0;
    map->fadeFrom = 0;
    map->fadeTo = 0;
    map->color = 0;
    map->extraFile = 0;
    map->mapId = -1;
    FieldMap_NewModels(map);
    return map;
}

void FieldMap_Dtor(FieldMap *map, int flags)
{
    if (map) {
        map->vtable = (void *)FieldMap_vtable;
        FieldMap_DeleteModels(map);
        FieldSettings_Dtor(((char *)&map->bgParams), 2);
        if (flags & 1)
            Mem_Free(map);
    }
}

void FieldMap_RequestPak(FieldMap *fieldMap, int mapId)
{
    char path[256];
    sprintf(path, s_pack_field_map_03d, mapId);
    Pak_Request(path, 0, -1, 0, 0);
    fieldMap->mapId = mapId;
}

void FieldMap_ReleasePak(FieldMap *map)
{
    char path[256];
    sprintf(path, s_pack_field_map_03d_pak, map->mapId);
    Pak_ReleaseByName((Addr)path);
    Pak_Release((Addr)(path));
}

void FieldMap_Release(FieldMap *map)
{
    int i;
    if (map->extraFile)
        File_Free(map->extraFile);
    if (BgField_GetId() == map->mapId) {
        for (i = 0; i < 5; i++) {
            BgFieldModel *model = &map->models[i];
            Model_Unload(&model->model);
            Model_Reset(&model->model);
            Model_ClearMotions(&model->model);
            model->flags = 0;
        }
        if (map->script) {
            Script_Dtor((Script *)map->script, 3);
            map->script = 0;
        }
    } else {
        for (i = 0; i < 5; i++) {
            BgFieldModel *model = &map->models[i];
            UvAnimData_Release((UvAnimData *)model->uvAnim);
            MaterialAnim_Release((MaterialAnim *)model->materialAnim);
            Motion_Release((Motion *)&model->motion);
            ColorAnim_Unload((ColorAnim *)&model->colorAnim);
            Model_Unload(&model->model);
            Model_Reset(&model->model);
            Model_ClearMotions(&model->model);
            model->flags = 0;
        }
        if (map->script) {
            Script_Dtor((Script *)map->script, 3);
            map->script = 0;
        }
        FieldMap_ReleasePak(map);
    }
}

void FieldMap_Draw(FieldMap *map)
{
    if (map->script) {
        int i;
        RenderTask_UpdateAll((MobLayout *)map->script);
        if (!map->hideEffects)
            BgField_ApplyCurrentFog();
        for (i = 0; i < 5; i++) {
            BgFieldModel *entry = &map->models[i];
            if (entry->flags & BG_MODEL_SHOWN)
                Model_Draw(&entry->model);
        }
        if (!map->hideEffects)
            ScreenFx_DrawWave();
        if (map->fadeLength >= 0)
            FieldMap_SetColor(map, map->color);
    }
}

void FieldMap_NewModels(FieldMap *map)
{
    int i;
    map->models = __vec_new(0, 5, sizeof(BgFieldModel), FieldModelSlot_Ctor);
    for (i = 0; i < 5; i++)
        map->models[i].flags = 0;
}

void FieldMap_DeleteModels(FieldMap *map)
{
    FieldMap_Release(map);
    if ((*(int *)&map->models) == 0) {
        return;
    }
    __vec_delete((*(int *)&map->models), -1, 0x6C0, &FieldModelSlot_Dtor, 1, 0);
    (*(int *)&map->models) = 0;
}

void FieldMap_SaveBloom(FieldMap *map)
{
    map->bloom[0] = g_GameState.screenParams[0];
    map->bloom[1] = g_GameState.screenParams[1];
    map->bloom[2] = g_GameState.screenParams[2];
    map->bloom[3] = g_GameState.screenParams[3];
}

void FieldMap_RestoreBloom(FieldMap *map)
{
    g_GameState.screenParams[0] = map->bloom[0];
    g_GameState.screenParams[1] = map->bloom[1];
    g_GameState.screenParams[2] = map->bloom[2];
    g_GameState.screenParams[3] = map->bloom[3];
}

void FieldMap_SetColor(FieldMap *map, int color)
{
    if (map->script) {
        for (int i = 0; i < 5; i++) {
            BgFieldModel *entry = &map->models[i];
            if (entry->flags & BG_MODEL_SHOWN) {
                Model *model = &entry->model;
                model->color = color;
                model->flags |= MODEL_COLOR_SET;
            }
        }
    }
}

typedef struct Sub {
    char p[0x1E0];
    int v;
} Sub;

void FieldMap_FadeBack(unsigned int *map, unsigned int duration)
{
    int color;
    if (map[1] != 0) {
        if (duration == 0) {
            map[0x19] = -1;
            map[0x18] = -1;
            FieldMap_SetColor((FieldMap *)map, map[0x15]);
            return;
        }
        map[0x19] = 0x1a * 0;
        map[0x18] = duration;
        color = (map[0x1a] = ((Sub *)AS_POINTER((*map) + 0x10))[0].v);
        map[0x1b] = map[0x15];
        map[0x1c] = map[0x1a];
    }
}

struct FieldMapView : FieldMap {
    void Fin(int c)
    {
        color = c;
        fadeLength = fadeTime = -1;
    }

    void Sc(int c) { color = c; }

    int Gc() const { return color; }

    void Rs() { fadeLength = fadeTime = -1; }
};

struct Slot {
    int flags;
    char p[0xC];
    char body[0x6B0];
};

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

inline int Lerp(const int &from, const int &to, const int &n, const int &t)
{
    unsigned char r2 = (from >> 0 & 0xFFu) + (int)((to >> 0 & 0xFF) - (from >> 0 & 0xFFu)) / (float)n * t;
    unsigned char g2 = (from >> 8 & 0xFFu) + (int)((to >> 8 & 0xFF) - (from >> 8 & 0xFFu)) / (float)n * t;
    unsigned char b2 = (from >> 16 & 0xFFu) + (int)((to >> 16 & 0xFF) - (from >> 16 & 0xFFu)) / (float)n * t;
    unsigned char a2 = (from >> 24 & 0xFFu) + (int)((to >> 24 & 0xFF) - (from >> 24 & 0xFFu)) / (float)n * t;
    return (a2 << 24 | b2 << 16) | (g2 << 8 | r2);
}

void FieldMap_Update(FieldMapView *map)
{
    if (map->script) {
        Script_Update((Script *)map->script, 0);
        for (int i = 0; i < 5; i++)
            if (((Slot *)map->models)[i].flags & BG_MODEL_SHOWN)
                Model_Update((Model *)(((Slot *)map->models)[i].body));
        if (map->fadeLength >= 0) {
            if (map->fadeLength != map->fadeTime)
                map->color = Lerp(map->fadeFrom, map->fadeTo, map->fadeLength, map->fadeTime);
            else {
                map->color = map->fadeTo;
                map->Rs();
                FieldMap_SetColor(map, map->color);
            }
            map->fadeTime++;
            map->fadeTime = Clamp(map->fadeTime, 0, map->fadeLength);
        }
    }
}

void FieldMap_FadeDark(unsigned int *mapArg, int duration)
{
    FieldMap *map = (FieldMap *)mapArg;
    int color;
    if (map->script != 0) {
        if (duration == 0) {
            map->fadeTime = -1;
            map->fadeLength = -1;
            FieldMap_SetColor(map, 0xff282828);
            return;
        }
        map->fadeTime = 0;
        map->fadeLength = duration;
        {
            Model *model = &map->models->model;
            map->fadeFrom = (color = model->color);
        }
        map->fadeTo = -0xd7d7d8;
        map->color = map->fadeFrom;
    }
}

inline unsigned int *ModelFlagsPtr(Model *model)
{
    return &model->flags;
}

inline Script *NewScript()
{
    Script *script = 0;
    void *p = Mem_New(0xE0);
    if (p) {
        Script_Init((Script *)p);
        script = (Script *)p;
    }
    return script;
}

FORCE_INLINE void CopyLoadedModels(FieldMap *map)
{
    BgFieldModel *models = (BgFieldModel *)BgField_GetModels();
    for (int i = 0; i < 5; i++) {
        BgFieldModel *model = &map->models[i];
        if (model && models && (models[i].flags & BG_MODEL_SHOWN)) {
            model->flags = models[i].flags;
            Model_InitFrom(&model->model, &models[i].model, ModelFlagsPtr(&models[i].model)[0], 0);
            Model_CopyAnims(&model->model, &models[i].model);
            Model_SetScale(&model->model, 0.1f);
            if (model->model.motionCount)
                Model_PlayMotion(&model->model, 0, 0, 1, 0, 0.0f);
        }
    }
}

FORCE_INLINE void LoadMotion(FieldMap *map, char *filePath, int modelCount)
{
    BgFieldModel *model = &map->models[modelCount - 1];
    Motion_LoadAtHeapEnd((Motion *)&model->motion, filePath);
    model->motionId = 0;
    Model_AddMotion(&model->model, (Motion *)&model->motion);
    Model_PlayMotion(&model->model, 0, 0, 1, 0, 0.0f);
}

FORCE_INLINE void LoadUvAnim(FieldMap *map, char *filePath, int modelCount)
{
    BgFieldModel *model = &map->models[modelCount - 1];
    UvAnimData_LoadAtHeapEnd((UvAnimData *)model->uvAnim, filePath);
    Model_SetUvAnim(&model->model, (int *)model->uvAnim);
}

FORCE_INLINE void LoadMaterialAnim(FieldMap *map, char *filePath, int modelCount)
{
    BgFieldModel *model = &map->models[modelCount - 1];
    MaterialAnim_LoadAtHeapEnd((MaterialAnim *)model->materialAnim, filePath);
    Model_SetMaterialAnim(&model->model, (MaterialAnim *)model->materialAnim);
}

FORCE_INLINE void LoadColorAnim(FieldMap *map, char *filePath, int modelCount)
{
    BgFieldModel *model = &map->models[modelCount - 1];
    ColorAnim_LoadAtHeapEnd((ColorAnim *)&model->colorAnim, filePath);
    Model_SetColorAnim(&model->model, (Addr)(&model->colorAnim));
}

FORCE_INLINE void LoadFieldModel(FieldMap *map, char *filePath, int idValue, int modelCount, int i)
{
    BgFieldModel *model = &map->models[modelCount];
    if (modelCount == 0)
        Model_Load((unsigned int *)(&model->model), (UAddr)filePath, MODEL_OWN_TEXTURES | MODEL_ONE_LIST_FIELD, 0);
    else
        Model_Load((unsigned int *)(&model->model), (UAddr)filePath, MODEL_OWN_TEXTURES, 0);
    if (idValue == 0xAC && i == 0)
        Model_ShowMesh(&model->model, s_floor00Shape, 0);
    Model_SetScale(&model->model, 0.1f);
    model->flags |= BG_MODEL_SHOWN;
    // Original bug: i counts files, but there are only 3 colors, so this can hit the fade.
    map->modelColors[i] = model->model.color;
}

FORCE_INLINE void HideWaterMeshes(FieldMap *map)
{
    BgFieldModel *model = &map->models[1];
    if (model) {
        Model_ShowMesh(&model->model, s_ev_hasu_waterShape, 0);
        Model_ShowMesh(&model->model, s_ev_hasu_under10Shape, 0);
        Model_ShowMesh(&model->model, s_ev_water_AShape, 0);
        Model_ShowMesh(&model->model, s_ev_water_BShape, 0);
        Model_ShowMesh(&model->model, s_ev_hasu_bg01Shape, 0);
        Model_ShowMesh(&model->model, s_ev_hasuShape, 0);
        Model_ShowMesh(&model->model, s_ev_hasu_lightShape, 0);
    }
}

void FieldMap_Load(void *mapArg, int id, int arg2, int arg3)
{
    FieldMap *map = (FieldMap *)mapArg;
    int idValue = id;
    char path[0x100], scriptPath[0x100];
    map->mapId = id;
    sprintf(path, s_field_new_03d, (map->hideEffects = 0, idValue));
    map->script = NewScript();
    if (Area_UsesDungeonPaks(idValue))
        sprintf(scriptPath, s_field_new_03d_1000_dat, idValue);
    else
        sprintf(scriptPath, s_field_new_03d_0000_dat, idValue);
    Script_LoadFile(map->script, scriptPath);
    map->script->pc = Script_RunAt(map->script, map->script->pc);
    FieldDirectory dir;
    FieldDirectory_Ctor(&dir);
    if (BgField_GetId() == idValue) {
        CopyLoadedModels(map);
    } else if (FieldDirectory_Find(idValue, &dir)) {
        char tempPath[0x100];
        sprintf(tempPath, s_field_new_03d_0000_dat, idValue);
        Path_GetDir(tempPath, scriptPath);
        int uvCount = 0, motionCount = 0, materialCount = 0, colorCount = 0, modelCount = 0;
        int maxCount = 5;
        for (int i = 0; i < dir.fileCount; i++) {
            char *name = dir.entries[i];
            char *ext = Path_GetExt(name);
            if (ext) {
                char filePath[0x100];
                memset(filePath, 0, 0xFF);
                sprintf(filePath, s_fmt_s_s, scriptPath, name);
                if (!strcmp(ext, s_Im)) {
                    // Original bug: <= lets a sixth file through, but there are only 5 models.
                    if (modelCount <= maxCount) {
                        LoadFieldModel(map, filePath, idValue, modelCount, i);
                        modelCount++;
                    }
                } else if (!strcmp(ext, s_Imm)) {
                    if (motionCount <= maxCount) {
                        LoadMotion(map, filePath, modelCount);
                        motionCount++;
                    }
                } else if (!strcmp(ext, s_Imta)) {
                    if (uvCount <= maxCount) {
                        LoadUvAnim(map, filePath, modelCount);
                        uvCount++;
                    }
                } else if (!strcmp(ext, s_Impt)) {
                    if (materialCount <= maxCount) {
                        LoadMaterialAnim(map, filePath, modelCount);
                        materialCount++;
                    }
                } else if (!strcmp(ext, s_Imma)) {
                    if (colorCount <= maxCount) {
                        LoadColorAnim(map, filePath, modelCount);
                        colorCount++;
                    }
                } else if (!strcmp(ext, s_bin)) {
                    map->extraFile = 0;
                    map->extraFile = File_Load(filePath, 0, 0, -1, 0, 0);
                }
            }
        }
    }
    BgField_ApplyCurrentParam(idValue);
    if (idValue == 0x9D) {
        HideWaterMeshes(map);
    }
    if (idValue == 0x9E || idValue == 0x9F || idValue == 0xA0 || idValue == 0xA1)
        map->models[1].flags &= ~BG_MODEL_SHOWN;
    FieldMap_Update((FieldMapView *)map);
    FieldMap_SaveBloom(map);
    FieldDirectory_Dtor(&dir, 2);
}
