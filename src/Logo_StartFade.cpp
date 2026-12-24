#include "game/logo.h"

extern "C" void Logo_StartFade(Logo *logo, int p1, int p2, int p3)
{
    logo->fB4 = p1;
    logo->fB8 = p2;
    logo->fAC = 0;
    logo->fB0 = p3;
    logo->f70 = (((((((p1 << 24) >> 24) & 0xFF) << 24) | (((logo->f70 >> 16) & 0xFF) << 16)) | (((logo->f70 >> 8) & 0xFF) << 8)) | (logo->f70 & 0xFF));
}
