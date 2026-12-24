#include "game/equip_funcs.h"
#include "game/main_menu_equip_page_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/main_menu_item_page_funcs.h"
#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_save_page_funcs.h"
#include "game/main_menu_sg_page_funcs.h"
#include "game/main_menu_status_page_funcs.h"
#include "game/sg_pack_funcs.h"

extern "C" {
typedef struct Request
{
    int id;
    float time;
} Request;

typedef struct State
{
    char pad[0x49C];
    unsigned char ready;
    char gap49D[0x17];
    char job[0x18];
    float time;
    unsigned char done;
} State;

extern State g_MainMenu;
extern const char MainMenu_UpdateMain_method[1];
extern void MainMenu_SetState(void *, const char *, void *);

void MainMenu_ResetAndReleaseEquip(void)
{
    State *obj = &g_MainMenu;
    char *base = (char *)obj;
    char *task = obj->job;
    Request request;
    obj->ready = 0;
    MainMenu_SetState(task, MainMenu_UpdateMain_method, 0);
    MainMenu_SetPhase((ScreenState *)task, 0);
    MainMenuSgPage_Leave(base + 0x4B1);
    MainMenuEquipPage_Leave(base + 0x4B0);
    MainMenuStatusPage_Leave(base + 0x4AC);
    MainMenuSavePage_Leave(base + 0x4A4);
    MainMenuItemPage_Leave(base + 0x4A0);
    request.time = obj->time;
    request.id = -1;
    MainMenu_SetParam(task, (const MainMenuParams *)&request);
    obj->done = 0;
    MainMenu_CloseStub(base + 0x120);
    SgPack_Release();
    MainMenuPacks_Release();
    Equip_ReleasePack();
}
}
