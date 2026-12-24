#include "game/info_matrix.h"

extern "C" int InfoMatrix_GetLevel(int);
extern "C" int InfoMatrix_UpdateLevel(InfoMatrix* p0){ int r0 = InfoMatrix_GetLevel(p0->params.f0); p0->f6250 = r0; return r0; }
