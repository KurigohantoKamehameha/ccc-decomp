#include "game/funcs.h"
#include "game/protos.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_DialogText;
extern int g_DialogTextSize;

void Dialog_Unload(void) {
    FileRef_Free(&g_DialogText);
    g_DialogText = 0;
    g_DialogTextSize = 0;
    ResTable_Remove(0x41E);
    LayoutRes_Unload(0x41E);
}

#ifdef __cplusplus
}
#endif
