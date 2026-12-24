#include "game/funcs.h"
extern "C" char s_pack_gallery_pak[];
extern "C" char Gallery_Finish_method[];
extern "C" int Gallery_SetState(int, void*, int);
extern "C" int Gallery_ReleasePack(int p0){ Pak_Release((int)((&s_pack_gallery_pak))); int r1 = Gallery_SetState((p0 + 256), (&Gallery_Finish_method), 0); return r1; }
