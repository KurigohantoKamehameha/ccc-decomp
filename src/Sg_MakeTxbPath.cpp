#include "game/sg.h"

extern "C" char g_SgTxbPath[];
extern "C" char s_ssg_s_txb[];
extern "C" char s_interface_sg[];
extern "C" int Osioki_GetCharaCode(Sg*, int);
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, int);
extern "C" void* Sg_MakeTxbPath(Sg* p0){ int r0 = Osioki_GetCharaCode(p0, (*(int *)&p0->scrollBar.current.contentHeight)); if (r0 == 0) { return 0; } memset((&g_SgTxbPath), 0, 0x40); sprintf((&g_SgTxbPath), (&s_ssg_s_txb), (&s_interface_sg), r0); return (&g_SgTxbPath); }
