#include "game/logo.h"

extern "C" int Surface_Draw(void *, int);

extern "C" void Logo_Draw(Logo *logo)
{
    if (!((logo->flags & 1) != 0)) {
        Surface_Draw(((char *)&logo->surface), (logo->flags & 1));
    }
}
