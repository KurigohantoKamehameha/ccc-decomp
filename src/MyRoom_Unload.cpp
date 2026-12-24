#include "game/my_room.h"
#include "game/layout.h"

struct B {
    char pad[0x34];
    char done;
    char pad35[0x44 - 0x35];
    virtual ~B();
};

struct P2 {
    int a;
    int b;
};

extern "C" void Player_ReleaseModel(void);
extern "C" void NpcPack_Release(void);
extern "C" void Layout_Release(void *);
extern "C" void FileRef_Free(void *);
extern "C" P2 g_MyRoomPos;
extern "C" void *g_Sound;
extern "C" void Sound_FreeBank(void *, int);
extern "C" void MyRoom_FreeTexBank(MyRoom *);
extern "C" void TexBank_Free(int);
extern "C" void ResTable_Remove(int);
extern "C" void LayoutRes_Unload(int);
extern "C" char D_089BCDC0[1];
extern "C" void MyRoom_SetState(void *, void *, int);

extern "C" void MyRoom_Unload(MyRoom *myRoom)
{
    if (((B *)myRoom->view))
        ((B *)myRoom->view)->done = 1;
    if (((B *)myRoom->view)) {
        delete ((B *)myRoom->view);
        myRoom->view = 0;
    }
    Player_ReleaseModel();
    NpcPack_Release();
    Layout_Release((char *)myRoom + 0xB0);
    Layout_Release((char *)myRoom + 0x50);
    FileRef_Free(&g_MyRoomPos);
    g_MyRoomPos.a = 0;
    g_MyRoomPos.b = 0;
    FileRef_Free(&g_MyRoomPos);
    Sound_FreeBank(g_Sound, 4);
    Sound_FreeBank(g_Sound, 0x58);
    MyRoom_FreeTexBank(myRoom);
    TexBank_Free(0x299);
    ResTable_Remove(0x442);
    LayoutRes_Unload(0x445);
    LayoutRes_Unload(0x442);
    MyRoom_SetState((char *)myRoom + 0x110, D_089BCDC0, 0);
}
