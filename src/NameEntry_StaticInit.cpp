#include "game/name_entry_funcs.h"
#include "game/name_entry_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void NameEntry_StaticInit(void)
{
    (*(float *)((char *)(&g_NameEntryScrollBarPos) + 0)) = 471.0f;
    (*(float *)((char *)(&g_NameEntryScrollBarPos) + 4)) = 124.0f;
}

#ifdef __cplusplus
}
#endif
