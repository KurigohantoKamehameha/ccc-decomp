#include "game/scenes.h"
#include "game/game_flow_funcs.h"
#include "game/logo_funcs.h"
#include "game/mode_select_funcs.h"
#include "game/title_advice_funcs.h"
#include "game/title_funcs.h"
#include "game/title_scene_funcs.h"

extern "C" {
void TitleScene_Update(TitleScene *titleScene)
{
    switch (titleScene->step) {
    case 0:
        Logo_LoadAssets();
        titleScene->step++;
        break;
    case 1:
        if (Logo_IsDone()) {
            Logo_Close();
            titleScene->step++;
        }
        break;
    case 2:
        Title_LoadAssets();
        titleScene->step++;
        break;
    case 3:
        if (Title_IsDone()) {
            Title_Close();
            if (!Title_GetResult()) {
                titleScene->step++;
                ModeSelect_Open();
            } else {
                GameFlow_RequestNext((GameFlow *)GameFlow_Get());
                titleScene->step = -1;
            }
        }
        break;
    case 4:
        if (!ModeSelect_IsOpen()) {
            TitleAdvice_Open();
            titleScene->step++;
        }
        break;
    case 5:
        if (!TitleAdvice_IsOpen()) {
            GameFlow_RequestNext((GameFlow *)GameFlow_Get());
            titleScene->step = -1;
        }
        break;
    }
}
}
