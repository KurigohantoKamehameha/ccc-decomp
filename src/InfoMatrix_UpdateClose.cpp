#include "game/info_matrix.h"

extern "C" char InfoMatrix_Unload_method[];
extern "C" int InfoMatrix_SetState(void *, void*, int);
extern "C" int InfoMatrix_UpdateClose(InfoMatrix *p0){ int r0 = InfoMatrix_SetState(((char *)&p0->state), (&InfoMatrix_Unload_method), 0); return r0; }
