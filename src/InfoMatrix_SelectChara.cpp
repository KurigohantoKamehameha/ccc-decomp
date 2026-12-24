#include "game/info_matrix.h"
#include "game/info_matrix_ex_funcs.h"
#include "game/info_matrix_funcs.h"

extern "C" {
typedef struct D {
    int d[0x5EC / 4];
} D;

void InfoMatrix_SelectChara(InfoMatrix *matrix, void *id)
{
    D *d = (D *)InfoMatrix_GetRules(InfoMatrix_GetRulesId(matrix, (int)id));
    if (d)
        (*(D *)&matrix->rules) = *d;
    InfoMatrix_InitGroups(&matrix->current, (int)id, (const MenuGroupData *)((D *)&matrix->rules));
    InfoMatrixEx_UpdateSurface(matrix, id);
}
}
