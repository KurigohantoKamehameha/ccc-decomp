#include "game/funcs.h"
typedef struct Boot { char pad[0x48]; int step; } Boot;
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
extern void func_088714CC(void);
extern int func_0887150C(void);
void TitleScene_Update(Boot *b)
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
            func_088714CC();
            b->step++;
        }
        break;
    case 5:
        if (!func_0887150C()) {
            GameFlow_RequestNext(GameFlow_Get());
            b->step = -1;
        }
        break;
    }
}
