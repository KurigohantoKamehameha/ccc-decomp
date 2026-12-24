#include "game/layout.h"
#include "game/area_title.h"
#include "game/area_title_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif

extern const char D_089BBF88[1], D_089BBF98[1], D_089BBFAC[1], D_089BBFCC[1];

void AreaTitle_Update(AreaTitle *areaTitle)
{
    switch (areaTitle->state) {
    case 0:
        sprintf(areaTitle->name, D_089BBF88, D_089BBF98, areaTitle->index + 1);
        if (!LayoutRes_Load(D_089BBFAC, 0x3C, (void *)1) || !ResTable_Add(D_089BBFCC, 0x15) ||
            !TexBank_Load(areaTitle->name, 0x115, 0)) {
            areaTitle->state = 2;
            break;
        }
        Layout_Setup(&areaTitle->layout, 0x3C, 0x15, 0x115, 1, 1);
        Layout_PlayMotion(&areaTitle->layout, 0, 1, 0);
        areaTitle->state++;
        break;
    case 1:
        if (Layout_IsMotionStop(&areaTitle->layout))
            areaTitle->state++;
        break;
    case 2:
        AreaTitle_Close();
        return;
    }
    Layout_Update(&areaTitle->layout);
}
#ifdef __cplusplus
}
#endif
