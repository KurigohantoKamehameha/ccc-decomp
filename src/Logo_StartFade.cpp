#include "game/logo.h"

extern "C" void Logo_StartFade(Logo* p0, int p1, int p2, int p3){ p0->fB4 = p1; p0->fB8 = p2; p0->fAC = 0; p0->fB0 = p3; p0->f70 = (((((((p1 << 24) >> 24) & 0xFF) << 24) | (((p0->f70 >> 16) & 0xFF) << 16)) | (((p0->f70 >> 8) & 0xFF) << 8)) | (p0->f70 & 0xFF)); }
