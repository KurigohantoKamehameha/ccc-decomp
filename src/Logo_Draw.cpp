#include "game/logo.h"

extern "C" int Surface_Draw(void*, int);
extern "C" void Logo_Draw(Logo *logo)
{
    if (!((logo->fA4 & 1) != 0)) {
        Surface_Draw(((char *)&logo->f50), (logo->fA4 & 1));
    }
}
