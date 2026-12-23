#include "game/funcs.h"
#include "game/scenes.h"
extern int func_08889600(void);
extern void func_088895B8(void);
extern void Title_LoadAssets(void);
extern int func_088B4BF4(void);
extern void func_088B4A94(void);
extern int func_088B4C18(void);
extern void func_0888DACC(void);
extern int GameFlow_Get(void);
extern void GameFlow_RequestNext(int);
extern int func_0888DB0C(void);
extern void TitleAdvice_Open(void);
extern int TitleAdvice_IsOpen(void);
void TitleScene_Update(TitleScene *b)
{
    switch (b->step) {
    case 0:
        Logo_LoadAssets();
        b->step++;
        break;
    case 1:
        if (func_08889600()) {
            func_088895B8();
            b->step++;
        }
        break;
    case 2:
        Title_LoadAssets();
        b->step++;
        break;
    case 3:
        if (func_088B4BF4()) {
            func_088B4A94();
            if (!func_088B4C18()) {
                b->step++;
                func_0888DACC();
            } else {
                GameFlow_RequestNext(GameFlow_Get());
                b->step = -1;
            }
        }
        break;
    case 4:
        if (!func_0888DB0C()) {
            TitleAdvice_Open();
            b->step++;
        }
        break;
    case 5:
        if (!TitleAdvice_IsOpen()) {
            GameFlow_RequestNext(GameFlow_Get());
            b->step = -1;
        }
        break;
    }
}
