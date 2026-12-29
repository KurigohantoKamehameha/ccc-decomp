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

struct Off {
    int a, b, c, d, e, f;
    unsigned char g;

    Off(const Off &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g) {}
};

struct Item {
    int f0;
    const char *name[3];
    int f10, f14;
    float offsetY;
    int f1C;
};

template <int N> struct List {
    Item items[N];
    int count;

    Item *Get(int i) { return &items[i]; }
};

struct MyRoom {
    char p0[0x50];
    char layout[0x60];
    char layout2[0x60];
    char seq[0x14];
    Off off;
    char ind[0x70];
    int mode;
    char p1B4[0xC];
    List<5> l0;
    List<6> l1;
    List<6> l2;
    List<2> l3;
    List<6> l4;
    List<6> l5;
    char p5B8[0x2D];
    unsigned char glassPickerActive, legPickerActive, viewerActive, ready, iconVisible;
};

extern "C" {
extern const ScreenStateFunc MyRoom_UpdateSelect_method;
extern const ScreenStateFunc MyRoom_StartOpen_method;
}

inline void HideAll(MyRoom *myRoom)
{
    for (unsigned int i = 0; i < 6; i++) {
        Layout_ShowPartNamed((Layout *)myRoom->layout, (const char *)(((MyRoomPartNames *)g_MyRoomRows)[i].part), 0);
        Layout_ShowPartNamed((Layout *)myRoom->layout, (const char *)(((MyRoomPartNames *)g_MyRoomRows)[i].part2), 0);
        Layout_ShowPartNamed((Layout *)myRoom->layout, (const char *)(((MyRoomPartNames *)g_MyRoomRows)[i].part3), 0);
    }
}

inline void Show(MyRoom *myRoom, const char *n, const Vec2WAView &p)
{
    Layout_ShowPartNamed((Layout *)myRoom->layout, n, 1);
    Layout_SetPartOffsetNamed((Layout *)myRoom->layout, n, (const Vec2 *)&p);
}

template <int N> inline void ShowList(MyRoom *myRoom, List<N> &l)
{
    Item *item = l.items;
    for (int i = 0; i < l.count; i++) {
        Item *it = &item[i];
        Vec2WAView p(0.0f, it->offsetY);
        Layout_ShowPartNamed((Layout *)myRoom->layout, it->name[0], 1);
        Layout_SetPartOffsetNamed((Layout *)myRoom->layout, it->name[0], (const Vec2 *)&p);
        Layout_ShowPartNamed((Layout *)myRoom->layout, it->name[1], 1);
        Layout_SetPartOffsetNamed((Layout *)myRoom->layout, it->name[1], (const Vec2 *)&p);
        Layout_ShowPartNamed((Layout *)myRoom->layout, it->name[2], 1);
        Layout_SetPartOffsetNamed((Layout *)myRoom->layout, it->name[2], (const Vec2 *)&p);
    }
}

void MyRoom_Update(MyRoom *myRoom)
{
    if (!Backlog_IsOpen())
        MyRoom_CallState(myRoom->seq, myRoom);
    Off off = myRoom->off;
    if (MyRoom_IsState((ScreenState *)myRoom->seq, (*(const ScreenStateFunc *)&MyRoom_UpdateOpen_method)) ||
        MyRoom_IsState((ScreenState *)myRoom->seq, MyRoom_UpdateSelect_method) ||
        MyRoom_IsState((ScreenState *)myRoom->seq, MyRoom_StartOpen_method)) {
        if (myRoom->glassPickerActive == 1) {
            Vec2WAView p(off.c * 145.0f, off.d * 21.0f);
            Layout_SetPartOffsetNamed((Layout *)myRoom->layout, ("list_add"), (const Vec2 *)&p);
        } else if (myRoom->legPickerActive == 1) {
            Vec2WAView p(off.e * 145.0f, off.f * 21.0f);
            Layout_SetPartOffsetNamed((Layout *)myRoom->layout, ("list_add"), (const Vec2 *)&p);
        } else {
            Vec2WAView p(0.0f, off.a * 21.0f);
            Layout_SetPartOffsetNamed((Layout *)myRoom->layout, ("list_add"), (const Vec2 *)&p);
        }
        for (unsigned int i = 0; i < 6; i++) {
            Layout_ShowPartNamed(
                (Layout *)myRoom->layout, (const char *)(((MyRoomPartNames *)g_MyRoomRows)[i].part), 1);
            Layout_ResetPartOffsetNamed(
                (Layout *)myRoom->layout, (const char *)(((MyRoomPartNames *)g_MyRoomRows)[i].part));
            Layout_ShowPartNamed(
                (Layout *)myRoom->layout, (const char *)(((MyRoomPartNames *)g_MyRoomRows)[i].part2), 1);
            Layout_ResetPartOffsetNamed(
                (Layout *)myRoom->layout, (const char *)(((MyRoomPartNames *)g_MyRoomRows)[i].part2));
            Layout_ShowPartNamed(
                (Layout *)myRoom->layout, (const char *)(((MyRoomPartNames *)g_MyRoomRows)[i].part3), 1);
            Layout_ResetPartOffsetNamed(
                (Layout *)myRoom->layout, (const char *)(((MyRoomPartNames *)g_MyRoomRows)[i].part3));
        }
        switch (myRoom->mode) {
        case 0:
            HideAll(myRoom);
            ShowList(myRoom, myRoom->l0);
            break;
        case 2:
            HideAll(myRoom);
            ShowList(myRoom, myRoom->l1);
            break;
        case 3:
            HideAll(myRoom);
            ShowList(myRoom, myRoom->l2);
            break;
        case 4:
            HideAll(myRoom);
            ShowList(myRoom, myRoom->l3);
            break;
        case 7:
            HideAll(myRoom);
            ShowList(myRoom, myRoom->l4);
            break;
        case 9:
            HideAll(myRoom);
            ShowList(myRoom, myRoom->l5);
            break;
        }
    }
    Layout_Update((Layout *)myRoom->layout);
    Layout_Update((Layout *)myRoom->layout2);
    MenuIndicator_Update((Layout *)myRoom->ind);
    if (off.g == 1)
        MyRoom_Detach();
}
