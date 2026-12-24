#include "game/funcs.h"
#include "game/layout.h"
#include "game/my_room.h"

struct MyRoomItemView : MyRoomItem {
    void clear()
    {
        name = 0;
        part = 0;
        part2 = 0;
        part3 = 0;
        textId = -1;
        helpTextId = -1;
        offsetY = 0.0f;
        costumeId = -1;
    }
};

extern "C" {

typedef struct Menu
{
    char pad00[0x44];
    void *vtable;
    char pad48[0x8];
    char background[0x60];
    char main[0x60];
    char state[0x30];
    char popup[0x60];
    char file[0xC];
    int view;
    int mode;
    int page;
    int pendingResult;
    int result;
    MyRoomItemView topItems[5];
    int topCount;
    MyRoomItemView playerCostumes[6];
    int playerCostumeCount;
    MyRoomItemView servantCostumes[6];
    int servantCostumeCount;
    MyRoomItemView items3[2];
    int items3Count;
    MyRoomItemView maleItems[6];
    int maleItemCount;
    MyRoomItemView femaleItems[6];
    int femaleItemCount;
    int params[11];
    unsigned char changed;
    unsigned char glassPickerActive;
    unsigned char legPickerActive;
    unsigned char viewerActive;
    unsigned char ready;
    unsigned char iconVisible;
} Menu;

extern char D_08A2CEF0[1];
extern void *g_RootTask;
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
#define CLEAR_ITEMS(arr, n)                                                                                            \
    for (unsigned int i = 0; i < (n); i++) {                                                                           \
        (arr)[i].clear();                                                                                              \
    }

Menu *MyRoom_Ctor(MyRoom *myRoom)
{
    Menu *s = (Menu *)myRoom;
    Task_Ctor(s, 0);
    s->vtable = D_08A2CEF0;
    Layout_Init(s->background);
    Layout_Init(s->main);
    void *p110 = s->state;
    MyRoomState_Ctor(p110);
    Layout_Ctor(s->popup);
    FileBuf_Ctor(s->file);
    s->view = 0;
    s->mode = 0;
    s->page = 0;
    s->pendingResult = -1;
    s->result = -1;
    __vec_new(s->topItems, 5, 0x20, (void *)MyRoomItem_Ctor);
    s->topCount = 0;
    __vec_new(s->playerCostumes, 6, 0x20, (void *)MyRoomItem_Ctor);
    s->playerCostumeCount = 0;
    __vec_new(s->servantCostumes, 6, 0x20, (void *)MyRoomItem_Ctor);
    s->servantCostumeCount = 0;
    __vec_new(s->items3, 2, 0x20, (void *)MyRoomItem_Ctor);
    s->items3Count = 0;
    __vec_new(s->maleItems, 6, 0x20, (void *)MyRoomItem_Ctor);
    s->maleItemCount = 0;
    __vec_new(s->femaleItems, 6, 0x20, (void *)MyRoomItem_Ctor);
    s->femaleItemCount = 0;
    s->changed = 0;
    s->glassPickerActive = 0;
    s->legPickerActive = 0;
    s->viewerActive = 0;
    s->ready = 0;
    s->iconVisible = 1;
    CLEAR_ITEMS(s->topItems, 5);
    CLEAR_ITEMS(s->playerCostumes, 6);
    CLEAR_ITEMS(s->servantCostumes, 6);
    CLEAR_ITEMS(s->items3, 2);
    CLEAR_ITEMS(s->maleItems, 6);
    CLEAR_ITEMS(s->femaleItems, 6);
    for (unsigned int i = 0; i < 0xB; i++) {
        s->params[i] = 0;
    }
    MyRoom_BuildTopItems(s);
    MyRoom_BuildPlayerCostumes(s);
    MyRoom_BuildServantCostumes(s);
    MyRoom_BuildItems3(s);
    MyRoom_BuildItemsMale(s);
    MyRoom_BuildItemsFemale(s);
    Task_AddChild((int)(g_RootTask), (int)(s));
    Task_SetPriority(s, 2);
    MyRoom_SetState(p110, D_089BCDB0, 0);
    return s;
}
}
