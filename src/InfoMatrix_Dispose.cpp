#include "game/layout.h"
#include "game/info_matrix.h"
#include "game/info_matrix_state_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/info_matrix_groups_funcs.h"
#include "game/mem_funcs.h"
#include "game/info_matrix_rules_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/layout_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/info_matrix_globals.h"

extern "C" {
int __vec_delete(...);

void InfoMatrix_Dispose(InfoMatrix *matrix, unsigned int param_2)
{
    if (matrix != 0) {
        matrix->vtable = &InfoMatrix_vtable;
        ScrollBar_Dtor((char *)&matrix->scrollBar, 2);
        __vec_delete((char *)matrix->groups, 8, 0x810, InfoMatrixGroups_Dtor, 0, 0);
        InfoMatrixGroups_Dtor((int)((char *)&matrix->current), 2);
        InfoMatrixRules_Dtor((char *)matrix->rules, 2);
        FileBuf_Dtor((int)((char *)&matrix->text), 2);
        Layout_Dtor((Layout *)(int)(Layout *)((char *)&matrix->indicator12A0), 2);
        Layout_Dtor((Layout *)(int)(Layout *)((char *)&matrix->indicator1240), 2);
        InfoMatrixState_Dtor((char *)&matrix->state, 2);
        __vec_delete((char *)matrix->surfaces1120, 3, 0x50, Surface_Dtor, 0, 0);
        Surface_Dtor(&matrix->matrixIcon, 2);
        __vec_delete((char *)matrix->surfacesFE0, 3, 0x50, Surface_Dtor, 0, 0);
        __vec_delete((char *)matrix->surfacesEF0, 3, 0x50, Surface_Dtor, 0, 0);
        __vec_delete((char *)matrix->surfacesAE0, 0xd, 0x50, Surface_Dtor, 0, 0);
        __vec_delete((char *)matrix->surfaces860, 8, 0x50, Surface_Dtor, 0, 0);
        __vec_delete((char *)matrix->icons, 5, 0x50, Surface_Dtor, 0, 0);
        __vec_delete((char *)matrix->numbers, 8, 0x50, Surface_Dtor, 0, 0);
        __vec_delete((char *)matrix->charaIcons, 8, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete((Layout *)(int)(Layout *)((char *)&matrix->layout170), 2);
        Layout_Delete((Layout *)(int)(Layout *)((char *)&matrix->mainLayout), 2);
        Layout_Delete((Layout *)(int)(Layout *)((char *)&matrix->tabLayout), 2);
        Layout_Delete((Layout *)(int)(Layout *)((char *)&matrix->layout), 2);
        Task_Dtor((Task *)matrix, 0);
        if ((param_2 & 1) != 0) {
            Mem_Free(matrix);
        }
    }
    return;
}
}
