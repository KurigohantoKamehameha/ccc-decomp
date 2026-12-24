#include "game/layout.h"

struct T {
    char p0[0x44];
    void *vtable;
};

extern "C" char D_08A2CEF0[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Layout_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void Task_Dtor(void *, int);
extern "C" void MyRoomState_Dtor(void *, int);
extern "C" void Mem_Free(void *);

extern "C" void MyRoomTask_Dtor(void *t, int f)
{
    if ((T *)t) {
        ((T *)t)->vtable = (void *)D_08A2CEF0;
        FileBuf_Dtor(((char *)((T *)t) + 0x1A0), 2);
        Layout_Dtor(((char *)((T *)t) + 0x140), 2);
        MyRoomState_Dtor(((char *)((T *)t) + 0x110), 2);
        Layout_Delete(((char *)((T *)t) + 0xB0), 2);
        Layout_Delete(((char *)((T *)t) + 0x50), 2);
        Task_Dtor((T *)t, 0);
        if (f & 1)
            Mem_Free((T *)t);
    }
}
