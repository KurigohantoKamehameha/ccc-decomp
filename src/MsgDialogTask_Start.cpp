#include "game/msg_dialog_task.h"

extern "C" {

typedef struct MsgParam {
    int f0[0xA7];
} MsgParam;

extern char g_Pad[];
int MsgDialog_Start(void *, MsgParam);
void Pad_SetEnabled(void *, unsigned char, unsigned char);
void MsgDialogTask_Start(MsgDialogTask *obj, MsgParam p) {
    if (MsgDialog_Start(&obj->dialog, p) != 0) {
        int z1 = 0;
        int z2 = 0;
        obj->busy = 1;
        Pad_SetEnabled(&g_Pad, z1, z2);
    }
}

}
