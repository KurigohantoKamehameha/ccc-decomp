#include "game/funcs.h"
extern "C" {

extern char *g_TutorialNames[1];
extern char D_089BB858[1];
int sprintf(char *, const char *, ...);
void Tutorial_RequestPack(int i){ char buf[256]; sprintf(buf, D_089BB858, g_TutorialNames[i]); Pak_Request(buf, 0x400, -1, 0, 0); }

}
