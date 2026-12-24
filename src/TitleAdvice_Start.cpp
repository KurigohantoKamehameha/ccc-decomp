#include "game/title_advice.h"

#ifdef __cplusplus
extern "C" {
#endif
void LoadScreen_SetMode(int);

void TitleAdvice_Start(TitleAdvice *advice)
{
    advice->state = 0;
    advice->step = 0xA;
    LoadScreen_SetMode(1);
}

#ifdef __cplusplus
}
#endif
