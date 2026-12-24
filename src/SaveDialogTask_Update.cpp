#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"

extern "C" {
void SaveDialogTask_Update(void *arg0)
{
    void *temp_s1;
    if ((*((unsigned char *)(((signed char *)arg0) + 0x690))) != 0) {
        temp_s1 = (void *)(((signed char *)arg0) + 0x48);
        SaveDialog_Finish((SaveDialog *)temp_s1);
        if ((*((unsigned char *)(((signed char *)arg0) + 0x50))) == 0) {
            SaveDialogTask_End(arg0);
            if ((SaveDialog_GetResult((SaveDialog *)temp_s1, 1) == 2) && ((*((int *)(((signed char *)arg0) + 0x620))) == 1)) {
                SaveDialogTask_Request((SaveDialogTask *)arg0, *((int *)(((signed char *)arg0) + 0x68C)));
            }
        }
    }
}
}
