#include "game/screen_state.h"
#include "game/info_matrix.h"
#include "game/info_matrix_funcs.h"

extern "C" const ScreenStateFunc InfoMatrix_Unload_method;

void InfoMatrix_UpdateClose(InfoMatrix *matrix)
{
    InfoMatrix_SetState(&matrix->state, InfoMatrix_Unload_method, 0);
}
