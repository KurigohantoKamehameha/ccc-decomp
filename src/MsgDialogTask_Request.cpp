#include "game/msg_dialog_task.h"

extern "C" {

typedef struct MsgParam {
    int f0[0xA7];
} MsgParam;

extern void *D_08A29B10;
int SystemDialog_IsBusy(void *);
void MsgDialogTask_Start(MsgDialogTask *, MsgParam);
void MsgDialogTask_Request(MsgDialogTask *obj, MsgParam p) {
    if (obj->busy == 0 && obj->state == 0 && SystemDialog_IsBusy(D_08A29B10) == 0) {
        MsgDialogTask_Start(obj, p);
    }
}

}
