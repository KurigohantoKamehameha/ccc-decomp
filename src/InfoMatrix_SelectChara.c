#include "game/info_matrix.h"

typedef struct D { int d[0x5EC / 4]; } D;

void *func_0887D654(InfoMatrix *, void *);
D *InfoMatrix_GetRules(void *);
void InfoMatrix_InitGroups(void *, void *, D *);
void InfoMatrixEx_UpdateSurface(InfoMatrix *, void *);
void InfoMatrix_SelectChara(InfoMatrix *matrix, void *id)
{
    D *d = InfoMatrix_GetRules(func_0887D654(matrix, id));
    if (d)
        (*(D *)&matrix->rules) = *d;
    InfoMatrix_InitGroups(((char *)&matrix->current), id, ((D *)&matrix->rules));
    InfoMatrixEx_UpdateSurface(matrix, id);
}
