#include "game/pad.h"
struct Field;

#ifdef __cplusplus
extern "C" {
#endif
int Ui_AreAllDone();
int FieldScene_ClearPadToggle(void *);

void FieldScene_UpdatePadToggle(Field *arg0)
{
    if (Ui_AreAllDone() != 0) {
        if ((g_Pad.btn[1].pressed == 0) & 0xFF) {
            (*(unsigned char *)((char *)arg0 + 0x1F1)) =
                (unsigned char)((*(unsigned char *)((char *)arg0 + 0x1F1)) == 0);
        }
    } else {
        FieldScene_ClearPadToggle(arg0);
    }
}

#ifdef __cplusplus
}
#endif
