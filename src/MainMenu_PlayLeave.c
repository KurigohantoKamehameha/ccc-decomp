#include "game/layout_funcs.h"

void MainMenu_PlayLeave(Layout *set)
{
    Layout_PlayMotion(set + 3, 1, 1, 0);
    Layout_StartFadeOut(set + 4, 1.0f, 0.25f);
}
