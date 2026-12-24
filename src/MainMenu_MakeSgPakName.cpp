#include "game/main_menu.h"

extern "C" int SgEntry_GetCharaCode(int); extern "C" char g_MainMenuSgPakName[1]; extern "C" char s_pack_mainmenu_sg_s_02d[1];
extern "C" void memset(void *, int, int); extern "C" int sprintf(char *, const char *, ...);
extern "C" char *MainMenu_MakeSgPakName(MainMenu *q){ int v = SgEntry_GetCharaCode(q->f0); if (v) { int b = q->f4; if (b >= 0 && b < 4) { memset(g_MainMenuSgPakName, 0, 0x80); sprintf(g_MainMenuSgPakName, s_pack_mainmenu_sg_s_02d, v, b); return g_MainMenuSgPakName; } } return 0; }
