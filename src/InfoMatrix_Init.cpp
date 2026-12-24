#include "game/layout.h"
#include "game/info_matrix.h"
#include "game/file_buf_funcs.h"
#include "game/game_state_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/info_matrix_groups_funcs.h"
#include "game/info_matrix_rules_funcs.h"
#include "game/layout_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"

extern "C" {
struct S1 {
    char pad0[0x190C];
    int texts;
};

int Task_Ctor(void *, int);
int Task_AddChild(int, void *, int);
int __vec_new(void *, int, int, int (*)(void *));
int Layout_Ctor(Layout *);
int InfoMatrixState_Ctor(void *);
int InfoMatrix_SetState(void *, int *, int);
extern int InfoMatrix_LoadPack_method;
extern int g_RootTask;
extern int InfoMatrix_vtable;

void *InfoMatrix_Init(InfoMatrix *matrix, int openedFromGame, int arg2)
{
    int temp_a2;
    int var_a1;
    void *temp_s2;
    struct S1 *var_a0;

    Task_Ctor(matrix, 0);
    matrix->vtable = &InfoMatrix_vtable;
    Layout_Init(&matrix->layout);
    Layout_Init(&matrix->tabLayout);
    Layout_Init(&matrix->mainLayout);
    Layout_Init(&matrix->layout170);
    __vec_new(((char *)&matrix->charaIcons), 8, 0x50, (int (*)(void *))Surface_Ctor);
    __vec_new(((char *)&matrix->numbers), 8, 0x50, (int (*)(void *))Surface_Ctor);
    __vec_new(((char *)&matrix->icons), 5, 0x50, (int (*)(void *))Surface_Ctor);
    __vec_new(((char *)&matrix->surfaces860), 8, 0x50, (int (*)(void *))Surface_Ctor);
    __vec_new(((char *)&matrix->surfacesAE0), 0xD, 0x50, (int (*)(void *))Surface_Ctor);
    __vec_new(((char *)&matrix->surfacesEF0), 3, 0x50, (int (*)(void *))Surface_Ctor);
    __vec_new(((char *)&matrix->surfacesFE0), 3, 0x50, (int (*)(void *))Surface_Ctor);
    Surface_Ctor(&matrix->matrixIcon);
    __vec_new(((char *)&matrix->surfaces1120), 3, 0x50, (int (*)(void *))Surface_Ctor);
    temp_s2 = ((char *)&matrix->state);
    InfoMatrixState_Ctor(temp_s2);
    Layout_Ctor(&matrix->indicator1240);
    Layout_Ctor(&matrix->indicator12A0);
    matrix->openStep = 0;
    matrix->tab = 0;
    matrix->viewMode = 0;
    matrix->charaPanelState = 0;
    matrix->openedFromGame = openedFromGame;
    FileBuf_Ctor(&matrix->text);
    InfoMatrixRules_Ctor(matrix->rules);
    InfoMatrixGroups_Ctor(((char *)&matrix->current));
    __vec_new(((char *)&matrix->groups), 8, 0x810, (int (*)(void *))InfoMatrixGroups_Ctor);
    ScrollBar_Ctor(&matrix->scrollBar);
    matrix->level = 0;
    matrix->startChara = arg2;
    matrix->tabMoving = 0;
    var_a1 = 0;
    var_a0 = (S1 *)matrix;
    do {
        var_a0->texts = 0;
        var_a1 += 1;
        temp_a2 = var_a1 < 8;
        var_a0 = (S1 *)(void *)((signed char *)var_a0 + 4);
    } while (temp_a2 != 0);
    Task_AddChild(g_RootTask, matrix, temp_a2);
    Task_SetPriority((Backlog *)matrix, 7);
    InfoMatrix_SetState(temp_s2, &InfoMatrix_LoadPack_method, 0);
    LoadScreen_SetMode(0);
    if (matrix->openedFromGame == 1) {
        GameState_Set(1);
    }
    return matrix;
}
}
