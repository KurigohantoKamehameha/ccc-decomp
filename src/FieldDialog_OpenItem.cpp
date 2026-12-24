#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int Item_GetIconImage(int, int);
int PopupDialog_SetText(int, int, int);
int PopupDialog_SetNoPause(int, int);
int PopupDialog_SetMode(int, int);
int Text_GetNumberVar(int);

void FieldDialog_OpenItem(void *arg0, int arg1, int arg2, int arg3)
{
    int temp_s1;
    int temp_s3;

    temp_s3 = (int)(void *)((signed char *)arg0 + 0x50);
    PopupDialog_SetNoPause(temp_s3, arg2);
    PopupDialog_SetMode(temp_s3, arg3);
    PopupDialog_SetText(temp_s3, arg1, 0);
    temp_s1 = Text_GetNumberVar(0);
    (*(int *)((char *)arg0 + 0x168)) = Item_GetIconImage(temp_s1, Text_GetNumberVar(1));
    (*(int *)((char *)arg0 + 0x16C)) = -1;
    g_GameState.flags = (int)(g_GameState.flags | 0x100000);
}

#ifdef __cplusplus
}
#endif
