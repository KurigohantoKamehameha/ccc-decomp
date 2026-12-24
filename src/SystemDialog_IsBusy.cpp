#include "game/system_dialog.h"
#include "game/save_dialog_task.h"
#include "game/msg_dialog_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/msg_dialog_globals.h"

extern "C" {
typedef struct Data {
    int w[0xB1];
} Data;

typedef struct Req {
    unsigned char a, b;
    Data d;
    char *vt;
} Req;

typedef struct Src {
    char pad[0x48];
    unsigned char a, b;
    Data d;
} Src;

int SystemDialog_IsBusy(SystemDialog *systemDialog)
{
    Req q;
    int r = 0;
    int a;
    if (((SaveDialogTask *)systemDialog->saveDialog)->busy)
        r = 1;
    Src *s = ((Src *)systemDialog->msgDialog);
    q.vt = MsgDialog_vtable;
    q.a = s->a;
    q.b = s->b;
    q.d = s->d;
    a = q.a;
    MsgDialog_Dtor((MsgDialog *)&q, 2);
    if (a)
        r = 1;
    return r;
}
}
