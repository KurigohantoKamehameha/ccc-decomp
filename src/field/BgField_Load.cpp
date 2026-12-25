#include "game/bg_field.h"
#include "game/bg_field_model.h"
#include "game/dungeon_map.h"
#include "game/field_directory.h"
#include "game/material_anim_funcs.h"
#include "game/field_directory_funcs.h"
#include "game/field_funcs.h"
#include "game/design_data_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/model_funcs.h"
#include "game/uv_anim_data_funcs.h"
#include "game/file_funcs.h"
#include "game/dungeon_icon_funcs.h"
#include "game/collision_data_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/bust_tex_funcs.h"
#include "game/mem_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/libc_funcs.h"
#include "game/sound_funcs.h"
#include "game/treasure_funcs.h"
#include "game/dungeon_map_funcs.h"
#include "game/color_anim_funcs.h"
#include "game/path_funcs.h"
#include "game/var_funcs.h"
#include "game/collision_group_funcs.h"
#include "game/motion_funcs.h"
#include "game/bg_field_globals.h"
#include "game/sound_globals.h"
#include "game/sound_bank_globals.h"
#include "game/story_vars.h"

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

template <class T> struct Vector {
    T *start, *finish, *eos;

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
        T *f = Copy(start, pos, s);
        f = FillN(f, fill, x);
        Clear();
        Set(s, f, s + len);
    }

    void push_back(const T &x)
    {
        if (finish != eos) {
            Construct(finish, x);
            ++finish;
        } else
            Overflow(finish, x, TrueType(), 1u);
    }
};

struct BgFieldView {
    int id, flags;
    BgFieldModel *models;
    DungeonMap *map;
    void *partCollisions, *collision, *shadowCollision, *shadowSeen;
    char collisionList[0x60];
    void *design, *navigation;
    char p88[0x18];
    void *lightBox;
    char pA4[0x50];
    int waveColor, waveFlash;
    float waveFade, waveSteps;
    char p104[0x34];
    Vector<BgFieldModel *> mainModels, frontModels;
    char p150[0x18];
    Vector<int> soundBanks;
    char p174[0x28];
    int baseAmbient;
};

extern "C" {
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
                    if (strstr(name, "bg_shadow")) {
                        bgField->shadowCollision = CollisionData_Load(file, 0);
                        bgField->shadowSeen = CollisionData_NewSeenFlags((DesignData *)bgField->shadowCollision);
                    } else {
                        bgField->collision = CollisionData_Load(file, 0);
                        CollisionGroup_Init((CollisionGroup *)bgField->collisionList);
                        CollisionGroup_Add((int)bgField->collision, bgField->collisionList, 1, 0);
                    }
                } else if (!strcmp(ext, "fdw")) {
                    bgField->map = (DungeonMap *)DungeonMap_Load(file);
                    bgField->map->design = bgField->design;
                    if (Field_HasFlag(0x100))
                        bgField->map->flags &= ~2;
                    else
                        bgField->map->flags |= 2;
                    bgField->flags |= 1;
                } else if (!strcmp(ext, "nav")) {
                    bgField->navigation = NavGrid_Load(file);
                } else if (!strcmp(ext, "Im") && strstr(name, "bg")) {
                    if (modelCount <= maxCount) {
                        BgFieldModel *models = &bgField->models[modelCount];
                        if (modelCount == 0)
                            Model_Load((unsigned int *)(&models->model), (unsigned int)file, 0x12, 0);
                        else
                            Model_Load((unsigned int *)(&models->model), (unsigned int)file, 2, 0);
                        Model_SetScale(&models->model, 0.1f);
                        models->flags |= 1;
                        models->color = models->model.color;
                        modelCount++;
                    }
                } else if (!strcmp(ext, "Imm") && strstr(name, "bg")) {
                    if (motionCount <= maxCount) {
                        BgFieldModel *model = &bgField->models[modelCount - 1];
                        Motion_LoadFile((Motion *)&model->motion, file);
                        model->motionId = 0;
                        Model_AddMotion(&model->model, (Motion *)&model->motion);
                        Model_PlayMotion(&model->model, 0, 0, 1, 0, 0.0f);
                        motionCount++;
                    }
                } else if (!strcmp(ext, "Imta") && strstr(name, "bg")) {
                    if (uvCount <= maxCount) {
                        BgFieldModel *model = &bgField->models[modelCount - 1];
                        UvAnimData_LoadFile((UvAnimData *)model->uvAnim, file);
                        Model_SetUvAnim(&model->model, (int *)model->uvAnim);
                        uvCount++;
                    }
                } else if (!strcmp(ext, "Impt") && strstr(name, "bg")) {
                    if (materialCount <= maxCount) {
                        BgFieldModel *model = &bgField->models[modelCount - 1];
                        MaterialAnim_LoadFile((MaterialAnim *)model->materialAnim, file);
                        Model_SetMaterialAnim(&model->model, (MaterialAnim *)model->materialAnim);
                        materialCount++;
                    }
                } else if (!strcmp(ext, "Imma") && strstr(name, "bg")) {
                    if (colorCount <= maxCount) {
                        BgFieldModel *model = &bgField->models[modelCount - 1];
                        ColorAnim_Load((ColorAnim *)&model->colorAnim, file);
                        Model_SetColorAnim(&model->model, (int)(&model->colorAnim));
                        colorCount++;
                    }
                } else if (!strcmp(ext, "bin")) {
                    if (strstr(name, "treasure")) {
                        char list[0x100];
                        memset(list, 0, 0xFF);
                        sprintf(list, "cmn/treasure_%03d.bin", id);
                        Treasure_Load((int)list);
                    } else if (strstr(name, "lightbox")) {
                        bgField->lightBox = 0;
                        bgField->lightBox = File_Load(file, 0, 0, -1, 0, 0);
                    }
                } else if (!strcmp(ext, "phd") || !strcmp(ext, "pbd")) {
                    for (i = 0; i < 0xF1; i++) {
                        if (!strcmp(g_SoundBankFiles[i], name)) {
                            Sound_LoadBank((Sound *)g_Sound, i);
                            bgField->soundBanks.push_back(i);
                        }
                    }
                } else if (!strcmp(ext, "txb")) {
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
            } else if (strstr(name, "sound") && strstr(name, "se")) {
                for (int j = 0; j < 0xF1; j++) {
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
    if ((bgField->flags & 1) && bgField->map)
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
    bgField->waveColor = bgField->baseAmbient = 0xFF9B9B9B;
    bgField->waveSteps = bgField->waveFade = 1.0f;
    bgField->waveFlash = 0;
    FieldDirectory_Dtor(&dir, 2);
}
}