#include "game/funcs.h"
extern "C" {

void SaveDialogTask_Request(void *, int);
int SaveDialogTask_End(void *);
int SaveDialog_GetResult(void *, volatile unsigned char);

void SaveDialogTask_Update(void *arg0)
{
    void *temp_s1;
    if ((*((unsigned char *)(((signed char *)arg0) + 0x690))) != 0) {
        temp_s1 = (void *)(((signed char *)arg0) + 0x48);
        SaveDialog_Finish(temp_s1);
        if ((*((unsigned char *)(((signed char *)arg0) + 0x50))) == 0) {
            SaveDialogTask_End(arg0);
            if ((SaveDialog_GetResult(temp_s1, 1) == 2) && ((*((int *)(((signed char *)arg0) + 0x620))) == 1)) {
                SaveDialogTask_Request(arg0, *((int *)(((signed char *)arg0) + 0x68C)));
            }
        }
    }
}
}
