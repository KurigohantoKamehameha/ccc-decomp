#include "game/title_advice.h"
#include "game/load_screen_funcs.h"
#include "game/title_advice_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void TitleAdvice_Start(TitleAdvice *advice)
{
    advice->state = 0;
    advice->step = 0xA;
    LoadScreen_SetMode(1);
}

#ifdef __cplusplus
}
#endif
