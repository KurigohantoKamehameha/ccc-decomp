#include "game/info_matrix.h"

void InfoMatrix_SetParam(void *, InfoMatrixParams *);
void InfoMatrix_Finish(InfoMatrix *s)
{
    InfoMatrixParams t;
    t.chara = s->params.chara; t.f4 = s->params.f4; t.f8 = s->params.f8; t.fD = s->params.fD; t.finished = 1;
    InfoMatrix_SetParam(((char *)&s->state), &t);
}
