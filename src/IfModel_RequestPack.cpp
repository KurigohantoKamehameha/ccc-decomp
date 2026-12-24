#include "game/if_model_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/if_model_globals.h"

extern "C" {
extern char s_pack_s[1];

void IfModel_RequestPack(int i)
{
    char buf[256];
    sprintf(buf, s_pack_s, g_IfModelNames[i]);
    Pak_Request(buf, 0, -1, 0, 0);
}
}
