#include "game/game_over.h"
#include "game/file_buf_funcs.h"
#include "game/game_over_funcs.h"
#include "game/mem_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/task_funcs.h"
#include "game/game_over_globals.h"

void GameOver_Dtor(GameOver *over, int f)
{
    if (over) {
        over->vtable = (void *)GameOver_vtable;
        FileBuf_Release((FileBuffer *)&over->text);
        FileBuf_Dtor((int)((char *)&over->text), 2);
        PopupDialog_Dtor(&over->dialog, 2);
        Task_Dtor((Task *)over, 0);
        if (f & 1)
            Mem_Free(over);
    }
}
