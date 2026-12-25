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

struct Mo {
    int f0;

    int *P() { return &f0; }

    char _4[0x84];
    int f88;
    char _8[0x154];
    int f1E0;
};

struct Md {
    int f0;
    char _4[0xC];
    Mo f10;
    char _1[0x4C];
    int f240;
    char _2[0x20];
    int f264;
    char _3[4];
    int f26C, f270, f274;
    char _5[0x448];

    int F10() { return f10.f0; }
};

struct Dir {
    int n;
    char e[288][0x30];
    char pad[0x208];
};

struct S {
    Md *f0;
    Script *f4;
    unsigned char hideEffects;
    char pad9[0x4B];
    int modelColors[8];
    int extraFile;
    int mapId;
};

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
    S *map = (S *)mapArg;
    int idValue = id;
    char path[0x100], scriptPath[0x100];
    map->mapId = id;
    sprintf(path, s_field_new_03d, (map->hideEffects = 0, idValue));
    map->f4 = NewScript();
    if (Area_UsesDungeonPaks(idValue))
        sprintf(scriptPath, s_field_new_03d_1000_dat, idValue);
    else
        sprintf(scriptPath, s_field_new_03d_0000_dat, idValue);
    Script_LoadFile(map->f4, scriptPath);
    map->f4->pc = Script_RunAt(map->f4, map->f4->pc);
    Dir dir;
    FieldDirectory_Ctor((FieldDirectory *)&dir);
    if (BgField_GetId() == idValue) {
        Md *models = (Md *)BgField_GetModels();
        for (int i = 0; i < 5; i++) {
            Md *model = &map->f0[i];
            if (model && models && (models[i].f0 & 1)) {
                model->f0 = models[i].f0;
                Model_InitFrom((Model *)&model->f10, (Model *)&models[i].f10, models[i].f10.P()[0], 0);
                Model_CopyAnims((Model *)&model->f10, (Model *)&models[i].f10);
                Model_SetScale((Model *)&model->f10, 0.1f);
                if (model->f10.f88)
                    Model_PlayMotion((Model *)&model->f10, 0, 0, 1, 0, 0.0f);
            }
        }
    } else if (FieldDirectory_Find(idValue, (FieldDirectory *)&dir)) {
        char tempPath[0x100];
        sprintf(tempPath, s_field_new_03d_0000_dat, idValue);
        Path_GetDir(tempPath, scriptPath);
        int uvCount = 0, motionCount = 0, materialCount = 0, colorCount = 0, modelCount = 0;
        int maxCount = 5;
        for (int i = 0; i < dir.n; i++) {
            char *name = dir.e[i];
            char *ext = Path_GetExt(name);
            if (ext) {
                char filePath[0x100];
                memset(filePath, 0, 0xFF);
                sprintf(filePath, s_fmt_s_s, scriptPath, name);
                if (!strcmp(ext, s_Im)) {
                    if (modelCount <= maxCount) {
                        Md *model = &map->f0[modelCount];
                        if (modelCount == 0)
                            Model_Load((unsigned int *)(&model->f10), (unsigned int)filePath, 0x12, 0);
                        else
                            Model_Load((unsigned int *)(&model->f10), (unsigned int)filePath, 2, 0);
                        if (idValue == 0xAC && i == 0)
                            Model_ShowMesh((Model *)&model->f10, s_floor00Shape, 0);
                        Model_SetScale((Model *)&model->f10, 0.1f);
                        model->f0 |= 1;
                        map->modelColors[i] = model->f10.f1E0;
                        modelCount++;
                    }
                } else if (!strcmp(ext, s_Imm)) {
                    if (motionCount <= maxCount) {
                        Md *model = &map->f0[modelCount - 1];
                        Motion_LoadFileMode4((Motion *)&model->f26C, filePath);
                        model->f270 = 0;
                        Model_AddMotion((Model *)&model->f10, (Motion *)&model->f26C);
                        Model_PlayMotion((Model *)&model->f10, 0, 0, 1, 0, 0.0f);
                        motionCount++;
                    }
                } else if (!strcmp(ext, s_Imta)) {
                    if (uvCount <= maxCount) {
                        Md *model = &map->f0[modelCount - 1];
                        UvAnimData_LoadFileMode4((UvAnimData *)&model->f240, filePath);
                        Model_SetUvAnim((Model *)&model->f10, &model->f240);
                        uvCount++;
                    }
                } else if (!strcmp(ext, s_Impt)) {
                    if (materialCount <= maxCount) {
                        Md *model = &map->f0[modelCount - 1];
                        MaterialAnim_LoadFileMode4((MaterialAnim *)&model->f274, filePath);
                        Model_SetMaterialAnim((Model *)&model->f10, (MaterialAnim *)&model->f274);
                        materialCount++;
                    }
                } else if (!strcmp(ext, s_Imma)) {
                    if (colorCount <= maxCount) {
                        Md *model = &map->f0[modelCount - 1];
                        ColorAnim_LoadMode4((ColorAnim *)&model->f264, filePath);
                        Model_SetColorAnim((Model *)&model->f10, (int)(&model->f264));
                        colorCount++;
                    }
                } else if (!strcmp(ext, s_bin)) {
                    map->extraFile = 0;
                    map->extraFile = (int)File_Load(filePath, 0, 0, -1, 0, 0);
                }
            }
        }
    }
    BgField_ApplyCurrentParam(idValue);
    if (idValue == 0x9D) {
        Md *model = &map->f0[1];
        if (model) {
            Model_ShowMesh((Model *)&model->f10, s_ev_hasu_waterShape, 0);
            Model_ShowMesh((Model *)&model->f10, s_ev_hasu_under10Shape, 0);
            Model_ShowMesh((Model *)&model->f10, s_ev_water_AShape, 0);
            Model_ShowMesh((Model *)&model->f10, s_ev_water_BShape, 0);
            Model_ShowMesh((Model *)&model->f10, s_ev_hasu_bg01Shape, 0);
            Model_ShowMesh((Model *)&model->f10, s_ev_hasuShape, 0);
            Model_ShowMesh((Model *)&model->f10, s_ev_hasu_lightShape, 0);
        }
    }
    if (idValue == 0x9E || idValue == 0x9F || idValue == 0xA0 || idValue == 0xA1)
        map->f0[1].f0 &= ~1;
    FieldMap_Update((FieldMapView *)map);
    FieldMap_SaveBloom((FieldMap *)map);
    FieldDirectory_Dtor((FieldDirectory *)&dir, 2);
}
