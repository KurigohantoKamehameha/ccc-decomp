#include "game/info_matrix_funcs.h"

extern "C" {
struct A {
    int text;
    int textSize;
    int rules[8];
    int images[8];
};
extern struct A g_InfoMatrixFiles;
extern float g_InfoMatrixTextSize[2];
extern float g_DefaultTextSize;

void InfoMatrix_StaticInit(void)
{
    int i;
    g_InfoMatrixFiles.text = 0;
    g_InfoMatrixFiles.textSize = 0;
    for (i = 0; i < 8; i++) {
        g_InfoMatrixFiles.rules[i] = 0;
        g_InfoMatrixFiles.images[i] = 0;
    }
    g_InfoMatrixTextSize[0] = g_DefaultTextSize;
    g_InfoMatrixTextSize[1] = g_DefaultTextSize;
}
}
