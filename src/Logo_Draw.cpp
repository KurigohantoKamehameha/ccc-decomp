#include "game/logo.h"
#include "game/logo_funcs.h"
#include "game/surface_funcs.h"

void Logo_Draw(Logo *logo)
{
    if (!((logo->flags & 1) != 0)) {
        Surface_Draw((Surface *)&logo->surface);
    }
}
