#include "game/save.h"
#include "game/field_dialog_funcs.h"
#include "game/item_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/text_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldDialog_OpenItem(void *arg0, int arg1, int arg2, int arg3)
{
    int temp_s1;
    int temp_s3;

    temp_s3 = (int)(void *)((signed char *)arg0 + 0x50);
    PopupDialog_SetNoPause((PopupDialog *)temp_s3, arg2);
    PopupDialog_SetMode((PopupDialog *)temp_s3, arg3);
    PopupDialog_SetText((PopupDialog *)temp_s3, (const char *)arg1, 0);
    temp_s1 = Text_GetNumberVar(0);
    (*(int *)((char *)arg0 + 0x168)) = Item_GetIconImage(temp_s1, Text_GetNumberVar(1));
    (*(int *)((char *)arg0 + 0x16C)) = -1;
    g_GameState.flags = (int)(g_GameState.flags | 0x100000);
}

#ifdef __cplusplus
}
#endif
