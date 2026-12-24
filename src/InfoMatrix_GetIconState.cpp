#include "game/info_mat_pop_funcs.h"
#include "game/info_matrix_funcs.h"

extern "C" {
typedef struct Rules Rules;

int InfoMatrix_GetIconState(int id)
{
    if (id == 0x1D) {
        id = 0x1C;
    }
    Rules *rules = (Rules *)InfoMatrix_GetRulesById(id);
    if (!rules) {
        return 0;
    }

    Rules *volatile saved = rules;
    int key = InfoMatPop_GetIndex(id);
    int priority = InfoMatrix_CheckRule((MenuGroupData *)saved, 4, key);
    Rules *next = saved;
    if (priority) {
        return 2;
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)next, 5, key)) {
        return 1;
    }
    return 0;
}
}
