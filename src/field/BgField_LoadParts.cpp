#include "game/bg_field.h"
#include "game/field_model.h"
#include "game/field_model_funcs.h"
#include "game/model.h"
#include "game/dungeon_map.h"
#include "game/part_collision.h"
#include "game/vec.h"
#include "game/mem_funcs.h"
#include "game/path_funcs.h"
#include "game/part_collision_funcs.h"
#include "game/model_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
int DesignData_GetModelCount(void *);
char *DesignData_GetModel(void *, int);
int DesignData_GetModelInstances(void *, int);
short DesignData_GetModelFlags(void *, int);
void *__vec_new(int, int, int, void (*)(void));
}

inline void Setup(Model *model, int v)
{
    model->alpha = v;
    model->flags |= 0x40;
}

void BgField_LoadParts(BgField *bgField, const char *dir, int arg2)
{
    if (!bgField->map)
        return;
    char path[128];
    char base[128];
    const char *keys[3] = {"flor_ES", "secret_flor_link_", "flor_"};
    int count = DesignData_GetModelCount(bgField->map->design);
    if (!count)
        return;
    bgField->modelCount = count;
    bgField->map->models = (void **)Mem_NewArray(count * 4);
    FieldModel **models = (FieldModel **)bgField->map->models;
    for (int i = 0; i < count; i++) {
        char *name = DesignData_GetModel(bgField->map->design, i);
        int instances = DesignData_GetModelInstances(bgField->map->design, i);
        short flags = DesignData_GetModelFlags(bgField->map->design, i);
        if (instances == 0)
            instances = 1;
        if (*name) {
            Path_StripExt(name, base);
            sprintf(path, "%s/%s.psp.Im", dir, base);
            if (strstr(name, "flor")) {
                int add = 0;
                if (strstr(name, "flor_corner_01")) {
                    flags |= 2;
                    add = 2;
                }
                models[i] = (FieldModel *)FieldModel_New(path, instances, flags, 0x110, 0.1f);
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
                models[i] = (FieldModel *)FieldModel_New(path, instances, flags, 0x10, 0.1f);
                Setup(&models[i]->models->model, 0xFF);
                models[i]->flags |= 1;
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
            (PartCollision *)__vec_new(0, bgField->modelCount, 12, (void (*)())PartCollision_Ctor);
    bgField->map->grid = bgField->collision;
    BgField_InitParts(bgField);
    Vec3WA pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    BgField_UpdatePartFades(bgField, &pos, 4.0f);
}