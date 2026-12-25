#include "game/bg_field_model.h"
#include "game/field_directory.h"
#include "game/field_map.h"
#include "game/model.h"
#include "game/script.h"
#include "game/bg_field_funcs.h"
#include "game/model_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/path_funcs.h"
#include "game/color_anim_funcs.h"
#include "game/script_funcs.h"
#include "game/area_funcs.h"
#include "game/field_map_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/file_funcs.h"
#include "game/motion_funcs.h"
#include "game/field_directory_funcs.h"

inline unsigned int *ModelFlagsPtr(Model *model)
{
    return &model->flags;
}

extern "C" {
extern const char s_field_new_03d[1];
extern const char s_field_new_03d_1000_dat[1];
extern const char s_field_new_03d_0000_dat[1];
extern const char s_fmt_s_s[1];
extern const char s_Im[1];
extern const char s_floor00Shape[1];
extern const char s_Imm[1];
extern const char s_Imta[1];
extern const char s_Impt[1];
extern const char s_Imma[1];
extern const char s_bin[1];
extern const char s_ev_hasu_waterShape[1];
extern const char s_ev_hasu_under10Shape[1];
extern const char s_ev_water_AShape[1];
extern const char s_ev_water_BShape[1];
extern const char s_ev_hasu_bg01Shape[1];
extern const char s_ev_hasuShape[1];
extern const char s_ev_hasu_lightShape[1];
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
        BgFieldModel *models = (BgFieldModel *)BgField_GetModels();
        for (int i = 0; i < 5; i++) {
            BgFieldModel *model = &map->models[i];
            if (model && models && (models[i].flags & 1)) {
                model->flags = models[i].flags;
                Model_InitFrom(&model->model, &models[i].model, ModelFlagsPtr(&models[i].model)[0], 0);
                Model_CopyAnims(&model->model, &models[i].model);
                Model_SetScale(&model->model, 0.1f);
                if (model->model.motionCount)
                    Model_PlayMotion(&model->model, 0, 0, 1, 0, 0.0f);
            }
        }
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
                    if (modelCount <= maxCount) {
                        BgFieldModel *model = &map->models[modelCount];
                        if (modelCount == 0)
                            Model_Load((unsigned int *)(&model->model), (unsigned int)filePath, 0x12, 0);
                        else
                            Model_Load((unsigned int *)(&model->model), (unsigned int)filePath, 2, 0);
                        if (idValue == 0xAC && i == 0)
                            Model_ShowMesh(&model->model, s_floor00Shape, 0);
                        Model_SetScale(&model->model, 0.1f);
                        model->flags |= 1;
                        map->modelColors[i] = model->model.color;
                        modelCount++;
                    }
                } else if (!strcmp(ext, s_Imm)) {
                    if (motionCount <= maxCount) {
                        BgFieldModel *model = &map->models[modelCount - 1];
                        Motion_LoadFileMode4((Motion *)&model->motion, filePath);
                        model->motionId = 0;
                        Model_AddMotion(&model->model, (Motion *)&model->motion);
                        Model_PlayMotion(&model->model, 0, 0, 1, 0, 0.0f);
                        motionCount++;
                    }
                } else if (!strcmp(ext, s_Imta)) {
                    if (uvCount <= maxCount) {
                        BgFieldModel *model = &map->models[modelCount - 1];
                        UvAnimData_LoadFileMode4((UvAnimData *)model->uvAnim, filePath);
                        Model_SetUvAnim(&model->model, (int *)model->uvAnim);
                        uvCount++;
                    }
                } else if (!strcmp(ext, s_Impt)) {
                    if (materialCount <= maxCount) {
                        BgFieldModel *model = &map->models[modelCount - 1];
                        MaterialAnim_LoadFileMode4((MaterialAnim *)model->materialAnim, filePath);
                        Model_SetMaterialAnim(&model->model, (MaterialAnim *)model->materialAnim);
                        materialCount++;
                    }
                } else if (!strcmp(ext, s_Imma)) {
                    if (colorCount <= maxCount) {
                        BgFieldModel *model = &map->models[modelCount - 1];
                        ColorAnim_LoadMode4((ColorAnim *)&model->colorAnim, filePath);
                        Model_SetColorAnim(&model->model, (int)(&model->colorAnim));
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
    if (idValue == 0x9E || idValue == 0x9F || idValue == 0xA0 || idValue == 0xA1)
        map->models[1].flags &= ~1;
    FieldMap_Update((FieldMapView *)map);
    FieldMap_SaveBloom(map);
    FieldDirectory_Dtor(&dir, 2);
}
