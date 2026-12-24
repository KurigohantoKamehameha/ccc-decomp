#include "game/info_matrix.h"

typedef struct D { int d[0x5EC / 4]; } D;

void *func_0887D654(InfoMatrix *, void *);
D *InfoMatrix_GetRules(void *);
void InfoMatrix_InitGroups(void *, void *, D *);
void InfoMatrixEx_UpdateSurface(InfoMatrix *, void *);
void InfoMatrix_SelectChara(InfoMatrix *o, void *a)
{
    D *d = InfoMatrix_GetRules(func_0887D654(o, a));
    if (d)
        (*(D *)&o->rules) = *d;
    InfoMatrix_InitGroups(((char *)&o->current), a, ((D *)&o->rules));
    InfoMatrixEx_UpdateSurface(o, a);
}
