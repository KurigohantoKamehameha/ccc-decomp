#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/tutorial_funcs.h"

extern "C" {
extern char *g_TutorialNames[1];
extern char s_pack_tutorial_s[1];

void Tutorial_RequestPack(int i)
{
    char buf[256];
    sprintf(buf, s_pack_tutorial_s, g_TutorialNames[i]);
    Pak_Request(buf, 0x400, -1, 0, 0);
}
}
