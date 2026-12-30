#include "game/my_room.h"
#include "game/my_room_param.h"
#include "game/screen_state.h"
#include "game/layout.h"
#include "game/vec.h"
#include "game/backlog_funcs.h"
#include "game/layout_funcs.h"
#include "game/my_room_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/my_room_globals.h"

struct Vec2WAView : Vec2WA {
    Vec2WAView() {}

    Vec2WAView(float a, float b)
    {
        x = a;
        y = b;
    }
};

extern "C" {
extern const ScreenStateFunc MyRoom_UpdateSelect_method;
extern const ScreenStateFunc MyRoom_StartOpen_method;
}

inline void HideAll(MyRoom *myRoom)
{
    for (unsigned int i = 0; i < 6; i++) {
        Layout_ShowPartNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part, 0);
        Layout_ShowPartNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part2, 0);
        Layout_ShowPartNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part3, 0);
    }
}

inline void ShowItems(MyRoom *myRoom, MyRoomItem *items, const int &count)
{
    MyRoomItem *item = items;
    for (int i = 0; i < count; i++) {
        MyRoomItem *it = &item[i];
        Vec2WAView p(0.0f, it->offsetY);
        Layout_ShowPartNamed(&myRoom->background, it->part, 1);
        Layout_SetPartOffsetNamed(&myRoom->background, it->part, (const Vec2 *)&p);
        Layout_ShowPartNamed(&myRoom->background, it->part2, 1);
        Layout_SetPartOffsetNamed(&myRoom->background, it->part2, (const Vec2 *)&p);
        Layout_ShowPartNamed(&myRoom->background, it->part3, 1);
        Layout_SetPartOffsetNamed(&myRoom->background, it->part3, (const Vec2 *)&p);
    }
}

void MyRoom_Update(MyRoom *myRoom)
{
    if (!Backlog_IsOpen())
        MyRoom_CallState(myRoom->state, myRoom);
    MyRoomParam off = myRoom->param;
    if (MyRoom_IsState((ScreenState *)myRoom->state, (*(const ScreenStateFunc *)&MyRoom_UpdateOpen_method)) ||
        MyRoom_IsState((ScreenState *)myRoom->state, MyRoom_UpdateSelect_method) ||
        MyRoom_IsState((ScreenState *)myRoom->state, MyRoom_StartOpen_method)) {
        if (myRoom->glassPickerActive == 1) {
            Vec2WAView p(off.glassColumn * 145.0f, off.glassRow * 21.0f);
            Layout_SetPartOffsetNamed(&myRoom->background, ("list_add"), (const Vec2 *)&p);
        } else if (myRoom->legPickerActive == 1) {
            Vec2WAView p(off.legColumn * 145.0f, off.legRow * 21.0f);
            Layout_SetPartOffsetNamed(&myRoom->background, ("list_add"), (const Vec2 *)&p);
        } else {
            Vec2WAView p(0.0f, off.cursor * 21.0f);
            Layout_SetPartOffsetNamed(&myRoom->background, ("list_add"), (const Vec2 *)&p);
        }
        for (unsigned int i = 0; i < 6; i++) {
            Layout_ShowPartNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part, 1);
            Layout_ResetPartOffsetNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part);
            Layout_ShowPartNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part2, 1);
            Layout_ResetPartOffsetNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part2);
            Layout_ShowPartNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part3, 1);
            Layout_ResetPartOffsetNamed(&myRoom->background, ((MyRoomPartNames *)g_MyRoomRows)[i].part3);
        }
        switch (myRoom->mode) {
        case 0:
            HideAll(myRoom);
            ShowItems(myRoom, myRoom->topItems, myRoom->topCount);
            break;
        case 2:
            HideAll(myRoom);
            ShowItems(myRoom, myRoom->playerCostumes, myRoom->playerCostumeCount);
            break;
        case 3:
            HideAll(myRoom);
            ShowItems(myRoom, myRoom->servantCostumes, myRoom->servantCostumeCount);
            break;
        case 4:
            HideAll(myRoom);
            ShowItems(myRoom, myRoom->items3, myRoom->items3Count);
            break;
        case 7:
            HideAll(myRoom);
            ShowItems(myRoom, myRoom->maleItems, myRoom->maleItemCount);
            break;
        case 9:
            HideAll(myRoom);
            ShowItems(myRoom, myRoom->femaleItems, myRoom->femaleItemCount);
            break;
        }
    }
    Layout_Update(&myRoom->background);
    Layout_Update((Layout *)&myRoom->main);
    MenuIndicator_Update((Layout *)&myRoom->popup);
    if (off.finished == 1)
        MyRoom_Detach();
}
