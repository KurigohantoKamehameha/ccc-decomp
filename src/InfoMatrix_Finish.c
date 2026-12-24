#include "game/info_matrix.h"

void InfoMatrix_SetParam(void *, InfoMatrixParams *);
void InfoMatrix_Finish(InfoMatrix *matrix)
{
    InfoMatrixParams t;
    t.chara = matrix->params.chara; t.f4 = matrix->params.f4; t.f8 = matrix->params.f8; t.fD = matrix->params.fD; t.finished = 1;
    InfoMatrix_SetParam(((char *)&matrix->state), &t);
}
