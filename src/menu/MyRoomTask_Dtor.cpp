#include "game/my_room.h"
#include "game/layout.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/my_room_state_funcs.h"
#include "game/my_room_task_funcs.h"
#include "game/task_funcs.h"
#include "game/my_room_task_globals.h"

struct T {
    char p0[0x44];
    void *vtable;
};

void MyRoomTask_Dtor(MyRoom *room, int flags)
{
    if (room) {
        room->vtable = MyRoom_vtable;
        FileBuf_Dtor((int)&room->file, 2);
        Layout_Dtor(&room->popup, 2);
        MyRoomState_Dtor(room->state, 2);
        Layout_Delete(&room->main, 2);
        Layout_Delete(&room->background, 2);
        Task_Dtor((Task *)room, 0);
        if (flags & 1)
            Mem_Free(room);
    }
}
