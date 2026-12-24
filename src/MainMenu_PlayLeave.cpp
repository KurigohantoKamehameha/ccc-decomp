#include "game/layout_funcs.h"
#include "game/main_menu_funcs.h"

extern "C" {
void MainMenu_PlayLeave(Layout *set)
{
    Layout_PlayMotion((Layout *)(set + 3), 1, 1, 0);
    Layout_StartFadeOut((Layout *)(set + 4), 1.0f, 0.25f);
}
}
