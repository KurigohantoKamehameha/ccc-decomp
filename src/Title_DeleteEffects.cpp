#include "game/title_screen.h"
#include "game/effect_funcs.h"
#include "game/title_funcs.h"

void Title_DeleteEffects(Title *title)
{
    for (int i = 5; i >= 0; i--) {
        Effect_Delete(title->effects[i]);
        title->effects[i] = 0;
    }
    Effect *start = title->startEffect;
    title->effectFrame = 0;
    if (start) {
        Effect_Delete(start);
        title->startEffect = 0;
    }
}
