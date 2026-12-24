#include "game/game_over.h"
#include "game/popup_dialog_funcs.h"
#include "game/game_over_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/task_funcs.h"
#include "game/game_over_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *GameOver_Ctor(GameOver *over)
{
    Task_Ctor((Task *)over, 0);
    over->vtable = &GameOver_vtable;
    PopupDialog_CtorEx((PopupDialog *)(void *)((char *)&over->dialog), 3, 1);
    FileBuf_Ctor((FileRef *)(void *)((char *)&over->text));
    over->mob = 0;
    over->flags = 0;
    over->step = 0;
    over->choice = 0;
    over->loadStep = 0;
    return over;
}

#ifdef __cplusplus
}
#endif
