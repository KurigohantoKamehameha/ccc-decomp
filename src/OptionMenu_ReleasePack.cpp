#include "game/funcs.h"
extern "C" char s_pack_optionmenu_pak[];
extern "C" char OptionMenu_Finish_method[];
extern "C" int OptionMenu_SetState(int, void*, int);
extern "C" int OptionMenu_ReleasePack(int p0){ Pak_Release((int)((&s_pack_optionmenu_pak))); int r1 = OptionMenu_SetState((p0 + 2140), (&OptionMenu_Finish_method), 0); return r1; }
