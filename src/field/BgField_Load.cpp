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

extern "C" {
struct Mo {
    int flags;
    char _4[0x1DC];
    int color;
};

struct Md {
    int flags;
    char _4[0xC];
    Mo model;
    char _1[0x4C];
    int uvAnim;
    char _2[0x20];
    int colorAnim;
    char _3[4];
    int motion, motionId, materialAnim;
    char _5[0x43C];
    int color;
    char _6[8];
};

struct Set {
    void **models;
    int grid;
    void *design;
    int flags;
};

struct Dir {
    int n;
    char e[288][0x30];
    char pad[0x208];
};

extern const char D_08A200C8[1], D_08A200E0[1], D_08A200E8[1], D_08A200EC[1], D_08A200F0[1], D_08A200FC[1],
    D_08A20100[1], D_08A20104[1], D_08A20108[1], D_08A20110[1], D_08A20114[1], D_08A2011C[1], D_08A20124[1],
    D_08A2012C[1], D_08A20130[1], D_08A2013C[1], D_08A20154[1], D_08A20160[1], D_08A20164[1], D_08A20168[1],
    D_08A20170[1];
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
    Md *models;
    Set *map;
    void *partCollisions, *collision, *shadowCollision, *shadowSeen;
    char collisionList[0x60];
    void *design, *navigation;
    char p88[0x18];
    void *lightBox;
    char pA4[0x50];
    int waveColor, waveFlash;
    float waveFade, waveSteps;
    char p104[0x34];
    Vector<Md *> mainModels, frontModels;
    char p150[0x18];
    Vector<int> soundBanks;
    char p174[0x28];
    int baseAmbient;
};

extern "C" {
void BgField_Load(BgFieldView *bgField, int id)
{
    Dir dir;
    FieldDirectory_Ctor((FieldDirectory *)&dir);
    char path[0x100], base[0x100], file[0x100];
    int i;
    sprintf(path, D_08A200C8, id);
    Path_GetDir(path, base);
    bgField->id = id;
    BgField_ResetState(bgField);
    if (FieldDirectory_Find(id, (FieldDirectory *)&dir)) {
        int modelCount = 0, uvCount = 0, motionCount = 0, materialCount = 0, colorCount = 0;
        int maxCount = 5;
        for (i = 0; i < dir.n; i++) {
            char *name = dir.e[i];
            char *ext = Path_GetExt(name);
            if (ext) {
                memset(file, 0, 0xFF);
                sprintf(file, D_08A200E0, base, name);
                if (!strcmp(ext, D_08A200E8)) {
                    bgField->design = DesignData_Load(file);
                    BgField_AddAreaShapes((BgField *)bgField);
                } else if (!strcmp(ext, D_08A200EC)) {
                    if (strstr(name, D_08A200F0)) {
                        bgField->shadowCollision = CollisionData_Load(file, 0);
                        bgField->shadowSeen = CollisionData_NewSeenFlags((DesignData *)bgField->shadowCollision);
                    } else {
                        bgField->collision = CollisionData_Load(file, 0);
                        CollisionGroup_Init((CollisionGroup *)bgField->collisionList);
                        CollisionGroup_Add((int)bgField->collision, bgField->collisionList, 1, 0);
                    }
                } else if (!strcmp(ext, D_08A200FC)) {
                    bgField->map = (Set *)DungeonMap_Load(file);
                    bgField->map->design = bgField->design;
                    if (Field_HasFlag(0x100))
                        bgField->map->flags &= ~2;
                    else
                        bgField->map->flags |= 2;
                    bgField->flags |= 1;
                } else if (!strcmp(ext, D_08A20100)) {
                    bgField->navigation = NavGrid_Load(file);
                } else if (!strcmp(ext, D_08A20104) && strstr(name, D_08A20108)) {
                    if (modelCount <= maxCount) {
                        Md *models = &bgField->models[modelCount];
                        if (modelCount == 0)
                            Model_Load((unsigned int *)(&models->model), (unsigned int)file, 0x12, 0);
                        else
                            Model_Load((unsigned int *)(&models->model), (unsigned int)file, 2, 0);
                        Model_SetScale((Model *)&models->model, 0.1f);
                        models->flags |= 1;
                        models->color = models->model.color;
                        modelCount++;
                    }
                } else if (!strcmp(ext, D_08A20110) && strstr(name, D_08A20108)) {
                    if (motionCount <= maxCount) {
                        Md *model = &bgField->models[modelCount - 1];
                        Motion_LoadFile((Motion *)&model->motion, file);
                        model->motionId = 0;
                        Model_AddMotion((Model *)&model->model, (Motion *)&model->motion);
                        Model_PlayMotion((Model *)&model->model, 0, 0, 1, 0, 0.0f);
                        motionCount++;
                    }
                } else if (!strcmp(ext, D_08A20114) && strstr(name, D_08A20108)) {
                    if (uvCount <= maxCount) {
                        Md *model = &bgField->models[modelCount - 1];
                        UvAnimData_LoadFile((UvAnimData *)&model->uvAnim, file);
                        Model_SetUvAnim((Model *)&model->model, &model->uvAnim);
                        uvCount++;
                    }
                } else if (!strcmp(ext, D_08A2011C) && strstr(name, D_08A20108)) {
                    if (materialCount <= maxCount) {
                        Md *model = &bgField->models[modelCount - 1];
                        MaterialAnim_LoadFile((MaterialAnim *)&model->materialAnim, file);
                        Model_SetMaterialAnim((Model *)&model->model, (MaterialAnim *)&model->materialAnim);
                        materialCount++;
                    }
                } else if (!strcmp(ext, D_08A20124) && strstr(name, D_08A20108)) {
                    if (colorCount <= maxCount) {
                        Md *model = &bgField->models[modelCount - 1];
                        ColorAnim_Load((ColorAnim *)&model->colorAnim, file);
                        Model_SetColorAnim((Model *)&model->model, (int)(&model->colorAnim));
                        colorCount++;
                    }
                } else if (!strcmp(ext, D_08A2012C)) {
                    if (strstr(name, D_08A20130)) {
                        char list[0x100];
                        memset(list, 0, 0xFF);
                        sprintf(list, D_08A2013C, id);
                        Treasure_Load((int)list);
                    } else if (strstr(name, D_08A20154)) {
                        bgField->lightBox = 0;
                        bgField->lightBox = File_Load(file, 0, 0, -1, 0, 0);
                    }
                } else if (!strcmp(ext, D_08A20160) || !strcmp(ext, D_08A20164)) {
                    for (i = 0; i < 0xF1; i++) {
                        if (!strcmp(g_SoundBankFiles[i], name)) {
                            Sound_LoadBank((Sound *)g_Sound, i);
                            bgField->soundBanks.push_back(i);
                        }
                    }
                } else if (!strcmp(ext, D_08A1FE54)) {
                    if (strstr(name, D_08A1FE24)) {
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
                    } else if (strstr(name, D_08A1FE34)) {
                        int tex = DungeonIcon_FindIdByPath(name);
                        if (tex >= 0)
                            TexBank_Load(name, tex, 0);
                    }
                }
            } else if (strstr(name, D_08A20168) && strstr(name, D_08A20170)) {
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
    FieldDirectory_Dtor((FieldDirectory *)&dir, 2);
}
}
