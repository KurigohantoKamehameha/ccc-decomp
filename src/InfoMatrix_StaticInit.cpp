#include "game/info_matrix_funcs.h"
#include "game/text_globals.h"
#include "game/info_matrix_globals.h"

extern "C" {

void InfoMatrix_StaticInit(void)
{
    int i;
    g_InfoMatrixFiles.records.data = 0;
    g_InfoMatrixFiles.records.size = 0;
    for (i = 0; i < 8; i++) {
        g_InfoMatrixFiles.models[i] = 0;
        g_InfoMatrixFiles.images[i] = 0;
    }
    g_InfoMatrixTextSize.x = g_DefaultTextSize;
    g_InfoMatrixTextSize.y = g_DefaultTextSize;
}
}
