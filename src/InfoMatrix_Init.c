#include "game/layout.h"
#include "game/info_matrix.h"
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

void *InfoMatrix_Init(struct InfoMatrix *arg0, int arg1, int arg2) {
    int temp_a2;
    int var_a1;
    void *temp_s2;
    struct S1 *var_a0;

    List_Init(arg0, 0);
    arg0->vtable = &InfoMatrix_vtable;
    Layout_Init(&arg0->layout);
    Layout_Init(&arg0->tabLayout);
    Layout_Init(&arg0->mainLayout);
    Layout_Init(&arg0->layout170);
    __vec_new(((char *)&arg0->charaIcons), 8, 0x50, Surface_Ctor);
    __vec_new(((char *)&arg0->numbers), 8, 0x50, Surface_Ctor);
    __vec_new(((char *)&arg0->icons), 5, 0x50, Surface_Ctor);
    __vec_new(((char *)&arg0->surfaces860), 8, 0x50, Surface_Ctor);
    __vec_new(((char *)&arg0->surfacesAE0), 0xD, 0x50, Surface_Ctor);
    __vec_new(((char *)&arg0->surfacesEF0), 3, 0x50, Surface_Ctor);
    __vec_new(((char *)&arg0->surfacesFE0), 3, 0x50, Surface_Ctor);
    Surface_Ctor(((char *)&arg0->matrixIcon));
    __vec_new(((char *)&arg0->surfaces1120), 3, 0x50, Surface_Ctor);
    temp_s2 = ((char *)&arg0->state);
    InfoMatrixState_Ctor(temp_s2);
    Layout_Ctor(&arg0->indicator1240);
    Layout_Ctor(&arg0->indicator12A0);
    arg0->f1300 = 0;
    arg0->tab = 0;
    arg0->f1308 = 0;
    arg0->charaPanelState = 0;
    arg0->openedFromGame = arg1;
    FileBuf_Ctor(((char *)&arg0->text));
    InfoMatrixRules_Ctor(arg0->rules);
    InfoMatrixGroups_Ctor(((char *)&arg0->current));
    __vec_new(((char *)&arg0->groups), 8, 0x810, InfoMatrixGroups_Ctor);
    ScrollBar_Ctor(((char *)&arg0->scrollBar));
    arg0->level = 0;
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
    if (arg0->openedFromGame == 1) {
        GameState_Set(1);
    }
    return arg0;
}
