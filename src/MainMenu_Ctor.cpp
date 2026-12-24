#include "game/layout.h"
#include "game/main_menu.h"

extern "C" {
struct P {
    int a, b;
};

extern struct P MainMenu_UpdateMain_method2;
void Surface_Ctor(void *);
void Gauge_Ctor(void *);
void LayoutSet_Ctor(struct MainMenu *);
void Layout_Init(Layout *);
void __vec_new(void *, int, int, void *);
void FileBuf_Ctor(void *);
void MainMenuItemPage_Ctor(void *);
void MainMenuSavePage_Ctor(void *);
void MainMenuStatusPage_Ctor(void *);
void MainMenuEquipPage_Ctor(void *);
void MainMenuSgPage_Ctor(void *);
void MainMenuState_Ctor(void *);
void MainMenu_SetStateRef(void *, struct P *, void *);

struct MainMenu *MainMenu_Ctor(struct MainMenu *menu)
{
    struct P t, u;
    LayoutSet_Ctor(menu);
    Layout_Init(&menu->mainLayout);
    Layout_Init(&menu->textLayout);
    __vec_new(((char *)&menu->slashes), 3, 0x50, (void *)Surface_Ctor);
    Surface_Ctor(((char *)&menu->partnerImage));
    Surface_Ctor(((char *)&menu->playerImage));
    Surface_Ctor(((char *)&menu->sgImage));
    __vec_new(((char *)&menu->gauges), 3, 0x40, (void *)Gauge_Ctor);
    FileBuf_Ctor(((char *)&menu->text));
    menu->selection = 0;
    menu->f490 = 0;
    menu->moveDir = -1;
    menu->f498 = -1;
    menu->equipRequested = 0;
    MainMenuItemPage_Ctor(menu->itemPage);
    MainMenuSavePage_Ctor(menu->savePage);
    MainMenuStatusPage_Ctor(menu->statusPage);
    MainMenuEquipPage_Ctor(&menu->equipPage);
    MainMenuSgPage_Ctor(&menu->sgPage);
    MainMenuState_Ctor(((char *)&menu->state));
    menu->saveFinished = 0;
    menu->f4D1 = 0;
    u = MainMenu_UpdateMain_method2;
    t = u;
    MainMenu_SetStateRef(((char *)&menu->state), &t, 0);
    return menu;
}
}
