#include "game/layout.h"
#include "game/info_matrix.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/game_state_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/res_table_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
struct G {
    int a, b;
    void *rules[8];
    void *images[8];
};

extern struct G g_InfoMatrixFiles;
extern char InfoMatrix_ReleasePack_method[1];
void InfoMatrix_SetState(void *, char *, unsigned int);

void InfoMatrix_Unload(InfoMatrix *matrix)
{
    int i, j;
    if (matrix->openedFromGame == 1)
        GameState_Set(0);
    ScrollBar_Release(((char *)&matrix->scrollBar));
    MenuIndicator_Release(&matrix->indicator12A0);
    MenuIndicator_Release(&matrix->indicator1240);
    Layout_Release(&matrix->layout170);
    Layout_Release(&matrix->mainLayout);
    Layout_Release(&matrix->tabLayout);
    Layout_Release(&matrix->layout);
    for (i = 7; i >= 0; i--)
        TexBank_Free(i + 0x13E);
    TexBank_Free(0x13D);
    ResTable_Remove(0x423);
    ResTable_Remove(0x422);
    ResTable_Remove(0x421);
    ResTable_Remove(0x420);
    LayoutRes_Unload(0x422);
    LayoutRes_Unload(0x421);
    LayoutRes_Unload(0x420);
    LayoutRes_Unload(0x41F);
    for (j = 7; j >= 0; j--) {
        File_Free(g_InfoMatrixFiles.rules[j]);
        g_InfoMatrixFiles.rules[j] = 0;
        File_Free(g_InfoMatrixFiles.images[j]);
        g_InfoMatrixFiles.images[j] = 0;
    }
    FileRef_Free((FileRef *)&g_InfoMatrixFiles);
    InfoMatrix_SetState(((char *)&matrix->state), InfoMatrix_ReleasePack_method, 0);
}
}
