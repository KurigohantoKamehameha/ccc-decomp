#include "game/funcs.h"
#include "game/item_menu.h"
extern "C" char g_ItemMenuText[];
extern "C" char ItemMenu_ReleasePack_method[];
extern "C" int ScrollBar_Release(void *);
extern "C" int MenuIndicator_Release(void *);
extern "C" int FileRef_Free(void*);
extern "C" int ResTable_Remove(int);
extern "C" int ItemMenu_SetState(void *, void*, int);
extern "C" int ItemMenu_Unload(ItemMenu *p0){ ScrollBar_Release(((char *)&p0->scrollBar)); MenuIndicator_Release(((char *)&p0->indicator)); Layout_Release((void *)(((char *)&p0->layout))); FileRef_Free((&g_ItemMenuText)); TexBank_Free(0x135); ResTable_Remove(0x406); LayoutRes_Unload(0x406); int r7 = ItemMenu_SetState(((char *)&p0->state), (&ItemMenu_ReleasePack_method), 0); return r7; }
