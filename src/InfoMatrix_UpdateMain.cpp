#include "game/info_matrix.h"
#include "game/info_matrix_funcs.h"

extern "C" {
int InfoMatrix_UpdateDetail(...);

void InfoMatrix_UpdateMain(InfoMatrix *matrix)
{
    int iVar1;

    iVar1 = matrix->openStep;
    if (iVar1 < 2) {
        if (iVar1 > 0) {
            InfoMatrix_UpdateList((Screen *)matrix);
            return;
        }
    } else if (iVar1 < 3) {
        InfoMatrix_UpdateDetail(matrix);
    }
    return;
}
}
