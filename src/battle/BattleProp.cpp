#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"
#include "game/chara_pack_entry.h"
#include "game/field_model.h"
#include "game/field_model_funcs.h"
#include "game/mem_funcs.h"
#include "game/model.h"
#include "game/model_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/uv_anim_data_funcs.h"

BattleProp *BattleProp_Ctor(BattleProp *prop)
{
    prop->model = 0;
    prop->motions = 0;
    prop->motionIndex = -1;
    prop->updated = 0;
    prop->visible = 1;
    return prop;
}

void BattleProp_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void BattleProp_FreeModel(BattleProp *prop)
{
    if ((*(int *)&prop->model) == 0) {
        return;
    }
    FieldModel_Delete((FieldModel *)(*(int *)&prop->model));
    (*(int *)&prop->model) = 0;
}

int BattleProp_LoadMotions(BattleProp *prop, const char *file)
{
    int i;
    if (file) {
        prop->motions = MotionPak_Load(file, 0);
        if (prop->model && prop->motions) {
            for (i = 0; i < prop->motions->count; i++)
                Model_AddMotion((Model *)prop->model->models, (Motion *)((char *)prop->motions->motions + i * 8));
            return 1;
        }
    }
    return 0;
}

void BattleProp_FreeMotions(BattleProp *prop)
{
    int i;
    if (prop->model && prop->motions) {
        for (i = 0; i < prop->motions->count; i++)
            Model_RemoveMotion((Model *)prop->model->models, (Motion *)((char *)prop->motions->motions + i * 8));
        MotionPak_Release(prop->motions);
    }
}

int BattleProp_LoadUvAnim(BattleProp *prop, int file)
{
    if (file == 0)
        return 0;
    if (prop->model == 0)
        return 0;
    UvAnimData_LoadFileMode4((UvAnimData *)prop->model->uvAnim, (char *)file);
    Model_SetUvAnim((Model *)prop->model->models, (int *)prop->model->uvAnim);
    return 1;
}

int BattleProp_IsMotionDone(BattleProp *prop)
{
    if (prop->model == 0)
        return 0;
    if (prop->model->models == 0)
        return 0;
    int done = Model_IsMotionDone((Model *)prop->model->models);
    return done;
}

static inline void SetPaused(Model *model, unsigned char paused)
{
    if (model)
        model->motionPaused = paused;
}

void BattleProp_SetMotionFlag(BattleProp *prop, unsigned char paused)
{
    if (prop->model)
        SetPaused((Model *)prop->model->models, paused);
}

void BattleProp_ResetMotion(BattleProp **battleProp)
{
    struct BattleProp *prop = *battleProp;
    if (prop) {
        struct FieldModel *model = ((struct FieldModel *)prop->model);
        if (model) {
            model->paletteAnim.colors[4] = 0;
            model->paletteAnim.colors[5] = 0;
        }
    }
}

void BattleProp_SetVisible(BattleProp *prop, unsigned char visible)
{
    prop->visible = visible;
}

struct Mat {
    int m[16];
};

struct Item {
    char p[0x40];
    Mat m;
    char q[0x1C0];

    void Set(Mat v) { m = v; }

    void SetR(const Mat &v) { m = v; }

    void SetC(Mat v)
    {
        Mat t = v;
        m = t;
    }
};

struct List {
    Item *items;
    char p[0x490];
    int count;

    Item *At(int i) { return &items[i]; }
};

extern "C" {
void BattleProp_SetMatrix(BattleProp *prop, Mat src)
{
    if (((List *)prop->model))
        for (int i = 0; i < ((List *)prop->model)->count; i++) {
            Item *it = ((List *)prop->model)->At(i);
            if (it)
                it->m = src;
        }
}
}

typedef struct Info {
    char *items;
    char pad[0x490];
    int count;
} Info;

void BattleProp_Update(BattleProp *prop)
{
    Info *info = (Info *)prop->model;
    if (info) {
        int i = 0, offset = 0;
        for (; i < info->count; ++i, offset += 0x240) {
            void *item = info->items + offset;
            if (item) {
                Model_Update((Model *)item);
                info = (Info *)prop->model;
            }
        }
        if (prop->motions && prop->motionIndex >= 0 && Model_IsMotionDone((Model *)info->items)) {
            int next = prop->motionIndex + 1;
            int count = prop->motions->count;
            prop->motionIndex = next;
            if (next >= count) {
                prop->motionIndex = -1;
                BattleProp_ResetMotion((BattleProp **)prop);
            } else
                BattleProp_PlayNextMotion(prop, prop->motionIndex, 0);
        }
        prop->updated = 1;
    }
}

void BattleProp_Draw(BattleProp *prop)
{
    int i;
    if (((FieldModel *)prop->model) && prop->visible) {
        for (i = 0; i < ((FieldModel *)prop->model)->modelCount; i++) {
            FieldModelInstance *fieldModelInstance = (FieldModelInstance *)(&((FieldModel *)prop->model)->models[i]);
            if (fieldModelInstance)
                Model_Draw((Model *)fieldModelInstance);
        }
        prop->updated = 0;
    }
}

int BattleProp_LoadModel(BattleProp *prop, int name, float speed)
{
    prop->model = (FieldModel *)FieldModel_New((char *)name, 1, 0, 0, speed);
    return prop->model != 0;
}

void BattleProp_PlayMotion(BattleProp *prop, int motion, bool loop)
{
    if (prop->model && prop->model->models) {
        int next = 0;
        bool loopFlag = loop != 0;
        Model_PlayMotion((Model *)prop->model->models, 1, motion, loopFlag, next, 0.0f);
    }
}

void BattleProp_PlayNextMotion(BattleProp *prop, int motion, bool loop)
{
    if (prop->model && prop->model->models) {
        bool loopFlag = loop != 0;
        Model_PlayMotion((Model *)prop->model->models, 0, motion, loopFlag, 1, 0.0f);
    }
}
