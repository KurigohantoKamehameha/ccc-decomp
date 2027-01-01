#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/if_model.h"
#include "game/if_model_funcs.h"
#include "game/if_model_globals.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/pak_funcs.h"
#include "game/path_funcs.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"
#include "game/load_screen.h"

extern "C" {
extern char s_pack_s[UNSIZED], s_pack_s_pak[UNSIZED];
extern const char s_interface_ifmodel_s_txb[UNSIZED], s_interface_ifmodel_s_dat[UNSIZED],
    s_interface_ifmodel_s_mob[UNSIZED];
}

void IfModel_Open(int index, int loop, int priority)
{
    if (!g_IfModel) {
        IfModel *p = (IfModel *)Mem_New(0x5C);
        if (p) {
            IfModel_Ctor(p, index, loop, priority);
        }
    }
}

struct IfModelDtor {
    char pad[0x44];
    VTABLE
    VIRTUAL_DTOR(IfModelDtor);
};

void IfModel_Close(void)
{
    if (g_IfModel) {
        delete ((IfModelDtor *)g_IfModel);
        g_IfModel = 0;
    }
}

int IfModel_IsOpen(void)
{
    return g_IfModel != 0;
}

int IfModel_IsLoading(void)
{
    if (g_IfModel == 0)
        return 1;
    if (g_IfModel->state == 0)
        return 1;
    return 0;
}

int IfModel_IsMotionDone(void)
{
    if (g_IfModel == 0) {
        return 0;
    }
    if (g_IfModel->state != 0xA) {
        return 0;
    }
    if ((((Mob *)AS_POINTER(g_IfModel->mob))->flags & MOB_ENDED) == 0) {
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
    REF(unsigned char) * namePtr;
    int index;
    char *fmt;
    unsigned char buf[256];
    index = 0;
    fmt = s_pack_s_pak;
    namePtr = (REF(unsigned char) *)&g_IfModelNames;
    do {
        sprintf((char *)buf, fmt, *namePtr);
        Pak_ReleaseByName((Addr)buf);
        Pak_Release((Addr)buf);
        index = index + 1;
        namePtr = namePtr + 1;
    } while (index < 5);
}

void *IfModel_Ctor(IfModel *model, int index, int loop, int priority)
{
    Task_Ctor((Task *)model, 0);
    model->vtable = &IfModel_vtable;
    model->mob = 0;
    model->loop = loop;
    model->priority = priority;
    Task_AddChild(g_RootTask, (Task *)model);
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
    LoadScreen_SetMode(LOAD_SCREEN_DELAYED);
    sprintf(path, s_pack_s, g_IfModelNames[index]);
    Pak_Request(path, 0, -1, 0, 0);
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
    LayoutRes_Load(path, 0x44, (int)1);
    sprintf(path, s_interface_ifmodel_s_mob, ifModel->modelId[g_IfModelNames]);
    ResTable_Add(path, 0x1C);
    Vec4 *posPtr = &pos;
    Mob_MoveRootParts(LayoutRes_Get(0x44, 1), (const Vec3A *)posPtr);
    Mob_SetFrame(LayoutRes_Get(0x44, 1), 0x10C);
    Mob_SetPriority(LayoutRes_Get(0x44, 1), ifModel->priority);
    Mob *mob = Mob_CreateOrFail(1, LayoutRes_Get(0x44, 1), -1, 0, 0);
    model = ifModel;
    IfModel *sValue = model;
    model->mob = (Addr)mob;
    *mob->packs = 0x1C;
    if (sValue->loop != 0)
        ((Mob *)AS_POINTER(model->mob))->flags |= MOB_LOOPS;
    Mob_Play(((Mob *)AS_POINTER(model->mob)), -1, 0, 0);
}

void IfModel_Unload(IfModel *model)
{
    char buf[256];
    LayoutRes_Unload(0x44);
    TexBank_Free(0x10C);
    ResTable_Remove(0x1C);
    if (model->mob)
        Mob_Delete((Mob *)AS_POINTER(model->mob));
    sprintf(buf, s_pack_s_pak, g_IfModelNames[model->modelId]);
    Pak_Release((Addr)buf);
}

void IfModel_UpdateStub(void *arg0)
{
}

void IfModel_Update(void *modelArg)
{
    IfModel *model = (IfModel *)modelArg;
    int state = model->state;
    switch (state) {
    case 0:
        if (Pak_PendingCount() == 0) {
            IfModel_LoadAssets(model);
            model->state = 0xA;
        case 10:
            Mob_Update((Mob *)AS_POINTER(model->mob));
            Mob_UpdateParts((MobLayout *)((Mob *)AS_POINTER(model->mob))->layout, 0, 0, 0);
            IfModel_UpdateStub(model);
        }
        return;
    }
}

void IfModel_Draw(IfModel *model)
{
    if (model->state == 10)
        Mob_Draw(((Mob *)AS_POINTER(model->mob))->layout, 0.0f, 0.0f, 0);
}

struct IfModel2 {
    char pad[0x48];
    REF(Mob) mob;
    char pad4C[4];
    int bank;
    int layoutId;
    int resId;
    char pad5C[0x68 - 0x5C];
    int priority;
    char name[4];
};

void IfModel_LoadAssets2(void *model)
{
    IfModel2 *o = (IfModel2 *)model;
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
    sprintf(path, "interface/ifmodel/%s.txb", name);
    TexBank_Load(path, o->bank, 0);
    memset(path, 0, 0xFF);
    sprintf(path, "interface/ifmodel/%s.dat", name);
    LayoutRes_Load(path, o->layoutId, (int)1);
    memset(path, 0, 0xFF);
    sprintf(path, "interface/ifmodel/%s.mob", name);
    ResTable_Add(path, o->resId);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(o->layoutId, 1), (const Vec3A *)pos);
    Mob_SetFrame((Script *)(void *)LayoutRes_Get(o->layoutId, 1), o->bank);
    Mob_SetPriority((Script *)(void *)LayoutRes_Get(o->layoutId, 1), o->priority);
    o->mob = Mob_CreateOrFail(1, (Script *)(void *)LayoutRes_Get(o->layoutId, 1), -1, 0, 0);
    *o->mob->packs = 0x1C;
    if (o->mob) {
        *o->mob->packs = 0x1C;
    }
}
