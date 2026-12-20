#include "game/funcs.h"
extern char *D_08A289B0[1];
extern char D_089B6418[1];
int sprintf(char *, const char *, ...);
void IfModel_RequestPack(int i)
{
    char buf[256];
    sprintf(buf, D_089B6418, D_08A289B0[i]);
    Pak_Request(buf, 0, -1, 0, 0);
}
