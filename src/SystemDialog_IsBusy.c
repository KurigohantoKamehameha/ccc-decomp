#include "game/system_dialog.h"

typedef struct Data { int w[0xB1]; } Data;
typedef struct Req { unsigned char a, b; Data d; char *vt; } Req;
typedef struct Src { char pad[0x48]; unsigned char a, b; Data d; } Src;
typedef struct Sub { char pad[0x50]; unsigned char busy; } Sub;

extern char MsgDialog_vtable[1];
void MsgDialog_Dtor(Req *, int);
int SystemDialog_IsBusy(SystemDialog *m)
{
    Req q;
    int r = 0;
    int a;
    if (((Sub *)m->saveDialog)->busy) r = 1;
    Src *s = ((Src *)m->msgDialog);
    q.vt = MsgDialog_vtable;
    q.a = s->a;
    q.b = s->b;
    q.d = s->d;
    a = q.a;
    MsgDialog_Dtor(&q, 2);
    if (a) r = 1;
    return r;
}
