#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/info_matrix.h"
extern "C" {

typedef int code(...);
extern char s_mtx_cha_s[1];

void InfoMatrixEx_SetCharacterImage(InfoMatrix *matrix, int image)
{
    Layout *p0;

    p0 = (Layout *)((void *)((char *)&matrix->layout));
    if (image < 0) {
        Layout_ShowPartNamed(p0, (int)s_mtx_cha_s, '\0');
    } else {
        Layout_ShowPartNamed(p0, (int)s_mtx_cha_s, '\x01');
        Layout_SetPartNamed(p0, (int)s_mtx_cha_s, image);
    }
    return;
}
}
