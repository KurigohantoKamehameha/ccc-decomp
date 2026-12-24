#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int FileRef_Free(int *);
int ResTable_Remove(int);
int SvtSelect_SetState(int, int *, int);
extern int SvtSelect_Finish_method;
extern int g_SvtSelectText;

void SvtSelect_Unload(int arg0)
{
    Layout_Release((void *)(arg0 + 0x50));
    TexBank_Free(0x296);
    ResTable_Remove(0x400);
    LayoutRes_Unload(0x402);
    FileRef_Free(&g_SvtSelectText);
    (*(int *)((char *)(&g_SvtSelectText) + 0)) = 0;
    (*(int *)((char *)(&g_SvtSelectText) + 4)) = 0;
    SvtSelect_SetState(arg0 + 0xB0, &SvtSelect_Finish_method, 0);
}

#ifdef __cplusplus
}
#endif
