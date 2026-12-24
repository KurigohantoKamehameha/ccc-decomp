#include "game/pad.h"
#include "game/field_scene_funcs.h"
#include "game/ui_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldScene_UpdatePadToggle(Field *arg0)
{
    if (Ui_AreAllDone() != 0) {
        if ((g_Pad.btn[1].pressed == 0) & 0xFF) {
            (*(unsigned char *)((char *)arg0 + 0x1F1)) =
                (unsigned char)((*(unsigned char *)((char *)arg0 + 0x1F1)) == 0);
        }
    } else {
        FieldScene_ClearPadToggle((FieldScene *)arg0);
    }
}

#ifdef __cplusplus
}
#endif
