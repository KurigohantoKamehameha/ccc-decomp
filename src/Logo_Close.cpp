#include "game/logo.h"
#include "game/logo_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/logo_globals.h"
#include "game/sound_globals.h"

void Logo_Close(void)
{
    if (g_Logo == 0)
        return;
    Sound_StopStream((Sound *)g_Sound);
    TexBank_Free(0x195);
    g_Logo->done = 1;
    g_Logo = 0;
}
