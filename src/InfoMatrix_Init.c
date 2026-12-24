#include "game/layout.h"

struct S0 { char pad0[0x44]; void *f44; char pad48[0x8]; Layout f50; Layout fB0; Layout f110; Layout f170; char f1D0[0x280]; char f450[0x280]; char f6D0[0x190]; char f860[0x280]; char fAE0[0x410]; char fEF0[0xF0]; char fFE0[0xF0]; char f10D0[0x50]; char f1120[0xF0]; char f1210[0x30]; Layout f1240; Layout f12A0; int f1300; int f1304; int f1308; int f130C; int f1310; char f1314[0xC]; char f1320[0x60C]; char f192C[0x810]; char f213C[0x4084]; char f61C0[0x90]; int f6250; int f6254; signed char f6258; };
struct S1 { char pad0[0x190C]; int f190C; };
int Layout_Init(Layout *);
int List_Init(void *, int);
int List_PushBack(int, void *, int);
int __vec_new(void *, int, int, int (*)(void *));
int FileBuf_Ctor(void *);
int GameState_Set(int);
int InfoMatrixRules_Ctor(void *);
int InfoMatrixGroups_Ctor(void *);
int Layout_Ctor(Layout *);
int LoadScreen_SetMode(int);
int ScrollBar_Ctor(void *);
int Surface_Ctor(void *);
int Task_SetPriority(void *, int);
int InfoMatrixState_Ctor(void *);
int InfoMatrix_SetState(void *, int *, int);
extern int InfoMatrix_LoadPack_method;
extern int g_TaskList;
extern int InfoMatrix_vtable;

void *InfoMatrix_Init(struct S0 *arg0, int arg1, int arg2) {
    int temp_a2;
    int var_a1;
    void *temp_s2;
    struct S1 *var_a0;

    List_Init(arg0, 0);
    arg0->f44 = &InfoMatrix_vtable;
    Layout_Init(&arg0->f50);
    Layout_Init(&arg0->fB0);
    Layout_Init(&arg0->f110);
    Layout_Init(&arg0->f170);
    __vec_new(arg0->f1D0, 8, 0x50, Surface_Ctor);
    __vec_new(arg0->f450, 8, 0x50, Surface_Ctor);
    __vec_new(arg0->f6D0, 5, 0x50, Surface_Ctor);
    __vec_new(arg0->f860, 8, 0x50, Surface_Ctor);
    __vec_new(arg0->fAE0, 0xD, 0x50, Surface_Ctor);
    __vec_new(arg0->fEF0, 3, 0x50, Surface_Ctor);
    __vec_new(arg0->fFE0, 3, 0x50, Surface_Ctor);
    Surface_Ctor(arg0->f10D0);
    __vec_new(arg0->f1120, 3, 0x50, Surface_Ctor);
    temp_s2 = arg0->f1210;
    InfoMatrixState_Ctor(temp_s2);
    Layout_Ctor(&arg0->f1240);
    Layout_Ctor(&arg0->f12A0);
    arg0->f1300 = 0;
    arg0->f1304 = 0;
    arg0->f1308 = 0;
    arg0->f130C = 0;
    arg0->f1310 = arg1;
    FileBuf_Ctor(arg0->f1314);
    InfoMatrixRules_Ctor(arg0->f1320);
    InfoMatrixGroups_Ctor(arg0->f192C);
    __vec_new(arg0->f213C, 8, 0x810, InfoMatrixGroups_Ctor);
    ScrollBar_Ctor(arg0->f61C0);
    arg0->f6250 = 0;
    arg0->f6254 = arg2;
    arg0->f6258 = 0;
    var_a1 = 0;
    var_a0 = arg0;
    do {
        var_a0->f190C = 0;
        var_a1 += 1;
        temp_a2 = var_a1 < 8;
        var_a0 = (void *)((signed char *)var_a0 + 4);
    } while (temp_a2 != 0);
    List_PushBack(g_TaskList, arg0, temp_a2);
    Task_SetPriority(arg0, 7);
    InfoMatrix_SetState(temp_s2, &InfoMatrix_LoadPack_method, 0);
    LoadScreen_SetMode(0);
    if (arg0->f1310 == 1) {
        GameState_Set(1);
    }
    return arg0;
}
