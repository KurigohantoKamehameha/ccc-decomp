#include "game/funcs.h"
#include "game/scenes.h"

extern "C" {
extern int Logo_IsDone(void);
extern void Logo_Close(void);
extern void Title_LoadAssets(void);
extern int Title_IsDone(void);
extern void Title_Close(void);
extern int Title_GetResult(void);
extern void ModeSelect_Open(void);
extern int GameFlow_Get(void);
extern void GameFlow_RequestNext(int);
extern int ModeSelect_IsOpen(void);
extern void TitleAdvice_Open(void);
extern int TitleAdvice_IsOpen(void);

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
                GameFlow_RequestNext(GameFlow_Get());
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
            GameFlow_RequestNext(GameFlow_Get());
            titleScene->step = -1;
        }
        break;
    }
}
}
