#include "game/funcs.h"
#include "game/layout.h"
extern "C" {

struct Item20 {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    float f18;
    int f1C;
    void clear() {
        f00 = 0;
        f04 = 0;
        f08 = 0;
        f0C = 0;
        f10 = -1;
        f14 = -1;
        f18 = 0.0f;
        f1C = -1;
    }
};
typedef struct {
    char pad00[0x44];
    void *vtable;
    char pad48[0x8];
    char f50[0x60];
    char fB0[0x60];
    char f110[0x30];
    char f140[0x60];
    char f1A0[0xC];
    int f1AC;
    int f1B0;
    int f1B4;
    int f1B8;
    int f1BC;
    Item20 f1C0[5];
    int f260;
    Item20 f264[6];
    int f324;
    Item20 f328[6];
    int f3E8;
    Item20 f3EC[2];
    int f42C;
    Item20 f430[6];
    int f4F0;
    Item20 f4F4[6];
    int f5B4;
    int f5B8[11];
    unsigned char f5E4;
    unsigned char f5E5;
    unsigned char f5E6;
    unsigned char f5E7;
    unsigned char f5E8;
    unsigned char f5E9;
} Menu;
extern char D_08A2CEF0[1];
extern void *g_TaskList;
extern char D_089BCDB0[1];
extern void Layout_Init(void *);
extern void MyRoomState_Ctor(void *);
extern void Layout_Ctor(void *);
extern void FileBuf_Ctor(void *);
extern void MyRoomItem_Ctor(void);
extern void *__vec_new(void *, int, int, void *);
extern void MyRoom_BuildTopItems(Menu *);
extern void MyRoom_BuildPlayerCostumes(Menu *);
extern void MyRoom_BuildServantCostumes(Menu *);
extern void MyRoom_BuildItems3(Menu *);
extern void MyRoom_BuildItemsMale(Menu *);
extern void MyRoom_BuildItemsFemale(Menu *);
extern void Task_SetPriority(Menu *, int);
extern void MyRoom_SetState(void *, const char *, int);
#define CLEAR_ITEMS(arr, n) \
    for (unsigned int i = 0; i < (n); i++) { \
        (arr)[i].clear(); \
    }
Menu *MyRoom_Ctor(Menu *s) {
    List_Init(s, 0);
    s->vtable = D_08A2CEF0;
    Layout_Init(s->f50);
    Layout_Init(s->fB0);
    void *p110 = s->f110;
    MyRoomState_Ctor(p110);
    Layout_Ctor(s->f140);
    FileBuf_Ctor(s->f1A0);
    s->f1AC = 0;
    s->f1B0 = 0;
    s->f1B4 = 0;
    s->f1B8 = -1;
    s->f1BC = -1;
    __vec_new(s->f1C0, 5, 0x20, (void *)MyRoomItem_Ctor);
    s->f260 = 0;
    __vec_new(s->f264, 6, 0x20, (void *)MyRoomItem_Ctor);
    s->f324 = 0;
    __vec_new(s->f328, 6, 0x20, (void *)MyRoomItem_Ctor);
    s->f3E8 = 0;
    __vec_new(s->f3EC, 2, 0x20, (void *)MyRoomItem_Ctor);
    s->f42C = 0;
    __vec_new(s->f430, 6, 0x20, (void *)MyRoomItem_Ctor);
    s->f4F0 = 0;
    __vec_new(s->f4F4, 6, 0x20, (void *)MyRoomItem_Ctor);
    s->f5B4 = 0;
    s->f5E4 = 0;
    s->f5E5 = 0;
    s->f5E6 = 0;
    s->f5E7 = 0;
    s->f5E8 = 0;
    s->f5E9 = 1;
    CLEAR_ITEMS(s->f1C0, 5);
    CLEAR_ITEMS(s->f264, 6);
    CLEAR_ITEMS(s->f328, 6);
    CLEAR_ITEMS(s->f3EC, 2);
    CLEAR_ITEMS(s->f430, 6);
    CLEAR_ITEMS(s->f4F4, 6);
    for (unsigned int i = 0; i < 0xB; i++) {
        s->f5B8[i] = 0;
    }
    MyRoom_BuildTopItems(s);
    MyRoom_BuildPlayerCostumes(s);
    MyRoom_BuildServantCostumes(s);
    MyRoom_BuildItems3(s);
    MyRoom_BuildItemsMale(s);
    MyRoom_BuildItemsFemale(s);
    List_PushBack((int)(g_TaskList), (int)(s));
    Task_SetPriority(s, 2);
    MyRoom_SetState(p110, D_089BCDB0, 0);
    return s;
}

}
