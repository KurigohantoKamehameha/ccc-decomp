#include "game/funcs.h"
#include "game/stl.h"
struct Item;
struct Obj { int f0; List<Item *> l; char p8[0x54 - 8]; int f54; int f58; char p5C[0x1EC - 0x5C]; int f1EC; };
extern "C" void Choice_Open(void);
extern "C" void Select_Open(void);
extern "C" void func_08871F14(void);
extern "C" void BgField_Create(void);
extern "C" void FieldTrigger_Init(void);
extern "C" void FieldAsset_InitCollisions(void);
extern "C" void FieldAsset_DestroyProps(void);
extern "C" void Treasure_Init(void);
extern "C" void Dialog_Create(void);
extern "C" void Backlog_Create(void);
extern "C" void ScreenFx_Reset(void);
extern "C" void *Task_GetChild(Obj *, int);
extern "C" void Task_SetEnabled(void *, unsigned char);
extern "C" void Task_SetPriority(void *, int);
extern "C" void *D_08A29A48;
extern "C" void FieldScene_Init(Obj *o)
{
    Choice_Open();
    Select_Open();
    func_08871F14();
    o->f54 = 0;
    o->f58 = 0;
    BgField_Create();
    FieldTrigger_Init();
    FieldAsset_InitCollisions();
    FieldAsset_DestroyProps();
    Treasure_Init();
    Dialog_Create();
    Backlog_Create();
    ScreenFx_Reset();
    Chara_InitCommon();
    for (int i = 0; i < (int)o->l.size(); i++)
        Task_SetEnabled(Task_GetChild(o, i), 0);
    o->f1EC = 0;
    List_PushBack((int)(D_08A29A48), (int)(o));
    Task_SetPriority(o, 3);
}
