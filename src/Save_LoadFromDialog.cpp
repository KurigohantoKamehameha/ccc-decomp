#include "game/libc_funcs.h"
#include "game/save_funcs.h"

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

extern "C" S1 *g_SystemDialog;
extern "C" char g_Save[];
extern "C" char D_67410[];

void Save_LoadFromDialog(void)
{
    memcpy((&g_Save), (const void *)(g_SystemDialog->saveDialog->f48 + 8), (unsigned int)(&D_67410));
    Save_ApplyLoaded();
    return;
}
