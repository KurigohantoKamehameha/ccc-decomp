#include "game/info_matrix.h"
#include "game/info_matrix_funcs.h"
#include "game/layout_funcs.h"

struct S2 {
    int images[1];
};

struct S3 {
    int images[1];
};

extern "C" S2 g_InfoMatrixTabImages;
extern "C" int g_InfoMatrixMtxTab00Part;
extern "C" S3 g_InfoMatrixCategoryImages;
extern "C" int g_InfoMatrixMtxCgr00Part;

void InfoMatrix_SetTabImages(InfoMatrix *matrix)
{
    if (!(matrix->tab < 0)) {
        if (!((matrix->tab < 4) == 0)) {
            Layout_SetPartNamed(
                &matrix->tabLayout, (const char *)g_InfoMatrixMtxTab00Part, g_InfoMatrixTabImages.images[matrix->tab]);
            Layout_SetPartNamed(
                &matrix->tabLayout, (const char *)g_InfoMatrixMtxCgr00Part, g_InfoMatrixCategoryImages.images[matrix->tab]);
        }
    }
}
