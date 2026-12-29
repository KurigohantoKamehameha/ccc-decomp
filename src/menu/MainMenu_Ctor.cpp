#include "game/layout.h"
#include "game/main_menu.h"
#include "game/main_menu_equip_page_funcs.h"
#include "game/gauge_funcs.h"
#include "game/main_menu_item_page_funcs.h"
#include "game/main_menu_status_page_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/main_menu_sg_page_funcs.h"
#include "game/surface_funcs.h"
#include "game/layout_set_funcs.h"
#include "game/layout_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/main_menu_save_page_funcs.h"

extern "C" {
struct P {
    int a, b;
};

extern struct P MainMenu_UpdateMain_method2;
void __vec_new(void *, int, int, void *);
void MainMenuState_Ctor(void *);

MainMenu *MainMenu_Ctor(MainMenu *menu)
{
    struct P t, u;
    LayoutSet_Ctor((Layout *)menu);
    Layout_Init(&menu->mainLayout);
    Layout_Init(&menu->textLayout);
    __vec_new(((char *)&menu->slashes), 3, 0x50, (void *)Surface_Ctor);
    Surface_Ctor(&menu->partnerImage);
    Surface_Ctor(&menu->playerImage);
    Surface_Ctor(&menu->sgImage);
    __vec_new(((char *)&menu->gauges), 3, 0x40, (void *)Gauge_Ctor);
    FileBuf_Ctor(&menu->text);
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
    MainMenu_SetStateRef((ScreenState *)&menu->state, (const ScreenStateFunc *)&t, 0);
    return menu;
}
}
