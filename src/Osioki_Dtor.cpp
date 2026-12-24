#include "game/layout.h"
#include "game/osioki.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/osioki_funcs.h"
#include "game/osioki_state_funcs.h"
#include "game/task_funcs.h"
extern "C" char Osioki_vtable[1];

void Osioki_Dtor(Osioki *osioki, int f)
{
    if (osioki) {
        osioki->vtable = (void *)Osioki_vtable;
        OsiokiState_Dtor(((char *)&osioki->state), 2);
        FileBuf_Dtor((int)((char *)&osioki->text), 2);
        Layout_Delete(&osioki->hpLayout, 2);
        Layout_Delete(&osioki->sgLayout, 2);
        Layout_Delete(&osioki->charaLayout, 2);
        Layout_Delete(&osioki->filterLayout, 2);
        Layout_Delete(&osioki->cursorLayout, 2);
        Layout_Delete(&osioki->selectLayout, 2);
        Layout_Delete(&osioki->startLayout, 2);
        Task_Dtor((Task *)osioki, 0);
        if (f & 1)
            Mem_Free(osioki);
    }
}
