#include "game/info_matrix.h"

extern "C" {
typedef struct D {
    int d[0x5EC / 4];
} D;

void *InfoMatrix_GetRulesId(InfoMatrix *, void *);
D *InfoMatrix_GetRules(void *);
void InfoMatrix_InitGroups(void *, void *, D *);
void InfoMatrixEx_UpdateSurface(InfoMatrix *, void *);

void InfoMatrix_SelectChara(InfoMatrix *matrix, void *id)
{
    D *d = InfoMatrix_GetRules(InfoMatrix_GetRulesId(matrix, id));
    if (d)
        (*(D *)&matrix->rules) = *d;
    InfoMatrix_InitGroups(((char *)&matrix->current), id, ((D *)&matrix->rules));
    InfoMatrixEx_UpdateSurface(matrix, id);
}
}
