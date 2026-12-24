#include "game/funcs.h"

extern "C" {
extern char *g_IfModelNames[1];
extern char s_pack_s[1];
int sprintf(char *, const char *, ...);

void IfModel_RequestPack(int i)
{
    char buf[256];
    sprintf(buf, s_pack_s, g_IfModelNames[i]);
    Pak_Request(buf, 0, -1, 0, 0);
}
}
