#include "game/mem_funcs.h"
#include "game/title_advice_funcs.h"
#include "game/title_advice_globals.h"

void TitleAdvice_Open(void)
{
    if (g_TitleAdvice != 0) {
        return;
    }
    int result = (int)Mem_New(0x58);
    if (result == 0) {
        return;
    }
    TitleAdvice_Ctor((TitleAdvice *)result);
}
