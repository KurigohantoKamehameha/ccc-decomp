#include "game/layout.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/my_room_state_funcs.h"
#include "game/my_room_task_funcs.h"
#include "game/task_funcs.h"

struct T {
    char p0[0x44];
    void *vtable;
};

extern "C" char D_08A2CEF0[1];
extern "C" void Layout_Dtor(void *, int);

void MyRoomTask_Dtor(void *t, int f)
{
    if ((T *)t) {
        ((T *)t)->vtable = (void *)D_08A2CEF0;
        FileBuf_Dtor((int)((char *)((T *)t) + 0x1A0), 2);
        Layout_Dtor(((char *)((T *)t) + 0x140), 2);
        MyRoomState_Dtor(((char *)((T *)t) + 0x110), 2);
        Layout_Delete((Layout *)((char *)((T *)t) + 0xB0), 2);
        Layout_Delete((Layout *)((char *)((T *)t) + 0x50), 2);
        Task_Dtor((Task *)((T *)t), 0);
        if (f & 1)
            Mem_Free((T *)t);
    }
}
