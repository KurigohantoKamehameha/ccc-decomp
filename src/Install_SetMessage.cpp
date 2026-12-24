#include "game/system_dialog.h"
#include "game/binder.h"
#include "game/binder_funcs.h"
#include "game/chunk_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/install_funcs.h"
#include "game/install_notice_funcs.h"
#include "game/libc_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"

extern "C" {
typedef struct P {
    int a;
    int b;
    char buf[0x200];
    int c;
    unsigned char d;
    int e;
    unsigned char f;
    int g;
    char pad[0x80];
} P;

typedef struct C {
    int p[3];
} C;

extern char D_089BE620[], D_089BE61C[];
void MsgDialogTask_Request(void *, P *);

int Install_SetMessage(int name, unsigned char off)
{
    Binder *x = Binder_Get();
    SystemDialog *g = g_SystemDialog;
    int r = 0;
    if (!SystemDialog_IsBusy(g)) {
        x->usesNotice = off;
        r = 1;
        if (!off) {
            P p;
            C c;
            void *t;
            FileBuf_Ctor((FileRef *)&c);
            t = g->msgDialog;
            p.a = 1;
            p.b = 0;
            p.d = 1;
            p.c = 0;
            p.f = 0;
            p.e = 2;
            p.g = 0;
            if (t && name) {
                FileBuf_Load((FileRef *)&c, (int)D_089BE620);
                int *s = (int *)Chunk_Find((int *)&c, name);
                sprintf(p.buf, D_089BE61C, s);
                MsgDialogTask_Request(t, &p);
                FileBuf_Release((FileBuffer *)&c);
            }
            FileBuf_Dtor((int)&c, 2);
        } else {
            void *v = (void *)InstallNotice_Get();
            if (name)
                InstallNotice_Open((InstallNotice *)v, 0);
        }
    }
    return r;
}
}
