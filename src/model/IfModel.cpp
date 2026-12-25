#include "game/if_model.h"
#include "game/if_model_funcs.h"
#include "game/if_model_globals.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"
#include "game/pak_funcs.h"
#include "game/path_funcs.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"

extern "C" {
extern char D_089BD6A0[1];
extern char D_089BD6BC[1];
extern char D_089BD6D8[1];
extern char s_pack_s[1], s_pack_s_pak[1];
extern const char s_interface_ifmodel_s_txb[1], s_interface_ifmodel_s_dat[1], s_interface_ifmodel_s_mob[1];
}

struct T;

void IfModel_Open(int index, int hidden, int priority)
{
    if (!g_IfModel) {
        struct T *p = (struct T *)Mem_New(0x5C);
        if (p) {
            IfModel_Ctor((IfModel *)p, index, hidden, priority);
        }
    }
}

struct B {
    char pad[0x44];
    virtual ~B();
};

void IfModel_Close(void)
{
    if (((B *)g_IfModel)) {
        delete ((B *)g_IfModel);
        g_IfModel = 0;
    }
}

int IfModel_IsOpen(void)
{
    return g_IfModel != 0;
}

int IfModel_IsLoaded(void)
{
    if (g_IfModel == 0)
        return 1;
    if (g_IfModel->state == 0)
        return 1;
    return 0;
}

struct S2 {
    int flags;
};

int IfModel_IsMotionDone(void)
{
    if (g_IfModel == 0) {
        return 0;
    }
    if (g_IfModel->state != 0xA) {
        return 0;
    }
    if ((((S2 *)g_IfModel->mob)->flags & 2) == 0) {
        return 0;
    }
    return 1;
}

void IfModel_RequestPack(int index)
{
    char buf[256];
    sprintf(buf, s_pack_s, g_IfModelNames[index]);
    Pak_Request(buf, 0, -1, 0, 0);
}

void IfModel_ReleaseAllPacks(void)
{
    unsigned char **namePtr;
    int index;
    char *fmt;
    unsigned char buf[256];
    index = 0;
    fmt = s_pack_s_pak;
    namePtr = (unsigned char **)&g_IfModelNames;
    do {
        sprintf((char *)buf, fmt, *namePtr);
        Pak_ReleaseByName((int)buf);
        Pak_Release((int)buf);
        index = index + 1;
        namePtr = namePtr + 1;
    } while (index < 5);
}

void *IfModel_Ctor(IfModel *model, int index, int hidden, int priority)
{
    Task_Ctor((Task *)model, 0);
    model->vtable = &IfModel_vtable;
    model->mob = 0;
    model->hidden = hidden;
    model->priority = priority;
    Task_AddChild((Task *)g_RootTask, (Task *)model);
    IfModel_BeginLoad(model, index);
    g_IfModel = model;
    return model;
}

void IfModel_Dtor(IfModel *model, int flags)
{
    if (model) {
        model->vtable = IfModel_vtable;
        IfModel_Unload(model);
        g_IfModel = 0;
        Task_Dtor((Task *)model, 0);
        if (flags & 1)
            Mem_Free(model);
    }
}

void IfModel_BeginLoad(IfModel *menu, int index)
{
    char path[256];
    menu->state = 0;
    menu->modelId = index;
    LoadScreen_SetMode(0);
    sprintf(path, s_pack_s, g_IfModelNames[index]);
    Pak_Request(path, 0, -1, 0, 0);
}

typedef struct MobHead {
    unsigned int flags;
    char p[0x18];
    int *f1C;
} MobHead;

static __inline int G58(IfModel **p)
{
    return (*p)->priority;
}

static __inline void SetK(MobHead *mob, int k)
{
    *mob->f1C = k;
}

static __inline void SetZyx(Vec4 *p, float z, float y, float x)
{
    p->x = x;
    p->y = y;
    p->z = z;
}

static __inline void Set(Vec4 *p, float x, float y, float z)
{
    p->x = x;
    p->y = y;
    p->z = z;
}

static __inline void SetPos(void *l, Vec4 *pos)
{
    Mob_MoveRootParts((Script *)l, (const Vec3A *)pos);
}

void IfModel_LoadAssets(IfModel *model)
{
    char path[0x100];
    float f = 136.0f;
    Vec4 pos;
    float z = 0;
    IfModel *ifModel = model;
    IfModel **pt = &ifModel;
    pos.x = 240.0f;
    int kindValue = model->modelId;
    pos.y = f;
    pos.z = z;
    sprintf(path, s_interface_ifmodel_s_txb, g_IfModelNames[kindValue]);
    TexBank_Load(path, 0x10C, 0);
    sprintf(path, s_interface_ifmodel_s_dat, ifModel->modelId[g_IfModelNames]);
    LayoutRes_Load(path, 0x44, (void *)1);
    sprintf(path, s_interface_ifmodel_s_mob, ifModel->modelId[g_IfModelNames]);
    ResTable_Add(path, 0x1C);
    Vec4 *posPtr = &pos;
    Mob_MoveRootParts(LayoutRes_Get(0x44, 1), (const Vec3A *)posPtr);
    Mob_SetFrame(LayoutRes_Get(0x44, 1), 0x10C);
    Mob_SetPriority(LayoutRes_Get(0x44, 1), ifModel->priority);
    MobHead *mob = (MobHead *)Mob_CreateOrFail(1, LayoutRes_Get(0x44, 1), -1, 0, 0);
    model = ifModel;
    IfModel *sValue = model;
    model->mob = (int)mob;
    *mob->f1C = 0x1C;
    if (sValue->hidden != 0)
        ((MobHead *)model->mob)->flags |= 1;
    Mob_Play(((Mob *)model->mob), -1, 0, 0);
}

void IfModel_Unload(IfModel *model)
{
    char buf[256];
    LayoutRes_Unload(0x44);
    TexBank_Free(0x10C);
    ResTable_Remove(0x1C);
    if (model->mob)
        Mob_Delete((Mob *)model->mob);
    sprintf(buf, s_pack_s_pak, g_IfModelNames[model->modelId]);
    Pak_Release((int)buf);
}

void IfModel_UpdateStub(void *arg0)
{
}

void IfModel_Update(void *model)
{
    int state;

    state = (*(int *)((char *)model + 0x50));
    switch (state) {
    case 0:
        if (Pak_PendingCount() == 0) {
            IfModel_LoadAssets((IfModel *)model);
            (*(int *)((char *)model + 0x50)) = 0xA;
        case 10:
            Mob_Update((Mob *)(*(void **)((char *)model + 0x48)));
            Mob_UpdateParts((MobLayout *)(*(int *)((char *)((*(void **)((char *)model + 0x48))) + 4)), 0, 0, 0);
            IfModel_UpdateStub(model);
        }
        return;
    }
}

struct DrawB {
    int x;
    void *p;
};

void IfModel_Draw(IfModel *model)
{
    if (model->state == 10)
        Mob_Draw((Script *)(((struct DrawB *)model->mob)->p), 0.0f, 0.0f, 0);
}

typedef struct X X;

typedef struct O O;

struct X {
    char p[0x1C];
    int *packs;
};

struct O {
    char p[0x48];
    struct X *mob;
    char q[4];
    int bank;
    int layoutId;
    int resId;
    char r[0x68 - 0x5C];
    int priority;
    char name[4];
};

void IfModel_LoadAssets2(void *model)
{
    O *o = (O *)model;
    float *pos;
    char name[256];
    char path[256];
    float v[4];
    v[0] = 240.0f;
    v[1] = 136.0f;
    v[2] = 0.0f;
    pos = v;
    Path_StripExt(o->name, name);
    Path_GetFileName(name, name);
    sprintf(path, D_089BD6A0, name);
    TexBank_Load(path, o->bank, 0);
    memset(path, 0, 0xFF);
    sprintf(path, D_089BD6BC, name);
    LayoutRes_Load(path, o->layoutId, (void *)1);
    memset(path, 0, 0xFF);
    sprintf(path, D_089BD6D8, name);
    ResTable_Add(path, o->resId);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(o->layoutId, 1), (const Vec3A *)pos);
    Mob_SetFrame((Script *)(void *)LayoutRes_Get(o->layoutId, 1), o->bank);
    Mob_SetPriority((Script *)(void *)LayoutRes_Get(o->layoutId, 1), o->priority);
    o->mob = (X *)Mob_CreateOrFail(1, (Script *)(void *)LayoutRes_Get(o->layoutId, 1), -1, 0, 0);
    *o->mob->packs = 0x1C;
    if (o->mob) {
        *o->mob->packs = 0x1C;
    }
}
