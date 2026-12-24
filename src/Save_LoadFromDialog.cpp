#include "game/libc_funcs.h"
#include "game/save_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/save.h"

struct S1;
struct S2;

struct S1 {
    char pad0[0x48];
    S2 *saveDialog;
};

struct S2 {
    char pad0[0x48];
    int f48;
};

void Save_LoadFromDialog(void)
{
    memcpy((&g_Save), (const void *)(((S1 *)g_SystemDialog)->saveDialog->f48 + 8), 0x67410);
    Save_ApplyLoaded();
    return;
}
