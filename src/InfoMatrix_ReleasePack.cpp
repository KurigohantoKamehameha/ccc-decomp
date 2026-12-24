#include "game/screen_state.h"
#include "game/info_matrix.h"
#include "game/info_matrix_funcs.h"
#include "game/pak_funcs.h"
extern "C" char s_pack_infomatrixex_pak[];
extern "C" const ScreenStateFunc InfoMatrix_Finish_method;

void InfoMatrix_ReleasePack(InfoMatrix *matrix)
{
    Pak_Release((int)((&s_pack_infomatrixex_pak)));
    InfoMatrix_SetState(&matrix->state, InfoMatrix_Finish_method, 0);
}
