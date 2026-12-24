#include "game/game_over_state_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int GameOverState_vtable;

int **GameOverState_Ctor(int **arg0)
{
    *arg0 = &GameOverState_vtable;
    return arg0;
}

#ifdef __cplusplus
}
#endif
