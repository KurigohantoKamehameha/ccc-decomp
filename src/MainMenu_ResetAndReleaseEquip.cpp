#include "game/screen_state.h"
#include "game/equip_funcs.h"
#include "game/main_menu_equip_page_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/main_menu_item_page_funcs.h"
#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_save_page_funcs.h"
#include "game/main_menu_sg_page_funcs.h"
#include "game/main_menu_status_page_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/main_menu_globals.h"

extern "C" {
typedef struct Request {
    int id;
    float time;
} Request;

extern const ScreenStateFunc MainMenu_UpdateMain_method;

void MainMenu_ResetAndReleaseEquip(void)
{
    MainMenu *obj = &g_MainMenu;
    char *base = (char *)obj;
    char *task = ((char *)&obj->state);
    Request request;
    obj->equipRequested = 0;
    MainMenu_SetState((ScreenState *)task, MainMenu_UpdateMain_method, 0);
    MainMenu_SetPhase((ScreenState *)task, 0);
    MainMenuSgPage_Leave(base + 0x4B1);
    MainMenuEquipPage_Leave(base + 0x4B0);
    MainMenuStatusPage_Leave(base + 0x4AC);
    MainMenuSavePage_Leave(base + 0x4A4);
    MainMenuItemPage_Leave(base + 0x4A0);
    request.time = obj->params.f4;
    request.id = -1;
    MainMenu_SetParam(task, (const MainMenuParams *)&request);
    obj->saveFinished = 0;
    MainMenu_CloseStub(base + 0x120);
    SgPack_Release();
    MainMenuPacks_Release();
    Equip_ReleasePack();
}
}
