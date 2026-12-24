#include "game/info_matrix.h"

extern "C" int InfoMatrixEx_GetResourceId();
extern "C" int Surface_SetResource(void *, int);
extern "C" int InfoMatrixEx_UpdateSurface(InfoMatrix *p0){ int r0 = InfoMatrixEx_GetResourceId(); int r1 = Surface_SetResource(((char *)&p0->surface10D0), r0); return r1; }
