#include "game/title_advice.h"

#ifdef __cplusplus
extern "C" {
#endif
void LoadScreen_SetMode(int);
void TitleAdvice_Start(TitleAdvice *advice)
{
    advice->f4C = 0;
    advice->f50 = 0xA;
    LoadScreen_SetMode(1);
}

#ifdef __cplusplus
}
#endif
