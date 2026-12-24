#include "game/funcs.h"
#include "game/protos.h"
#include "game/game_over.h"

#ifdef __cplusplus
extern "C" {
#endif
void * PopupDialog_CtorEx(void *, int, int);
extern int GameOver_vtable;

void *GameOver_Ctor(GameOver *over)
{
    List_Init(over, 0);
    over->vtable = &GameOver_vtable;
    PopupDialog_CtorEx(((void *)((char *)&over->dialog)), 3, 1);
    FileBuf_Ctor(((void *)((char *)&over->text)));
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
