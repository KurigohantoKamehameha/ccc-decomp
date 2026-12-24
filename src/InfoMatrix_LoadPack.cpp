#include "game/screen_state.h"
#include "game/info_matrix.h"
#include "game/state_prop.h"
#include "game/info_matrix_funcs.h"
#include "game/pak_funcs.h"

extern "C" char s_pack_infomatrixex[1];
extern "C" const ScreenStateFunc InfoMatrix_LoadAssets_method;

void InfoMatrix_LoadPack(InfoMatrix *matrix)
{
    switch (matrix->state.phase) {
    case 0:
        Pak_Request(s_pack_infomatrixex, 0, -1, 0, 0);
        InfoMatrix_SetPhase(&matrix->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            InfoMatrix_SetState(&matrix->state, InfoMatrix_LoadAssets_method, false);
        break;
    }
}
