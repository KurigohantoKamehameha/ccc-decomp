#include "game/funcs.h"
#include "game/protos.h"
#include "game/system_dialog.h"
#include "game/binder.h"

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

extern SystemDialog *g_SystemDialog;
extern char D_089BE620[], D_089BE61C[];
Binder *Binder_Get(void);
int SystemDialog_IsBusy(SystemDialog *);
int sprintf(char *, const char *, ...);
void MsgDialogTask_Request(void *, P *);
void *InstallNotice_Get(void);
void InstallNotice_Open(void *, int);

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
            FileBuf_Ctor(&c);
            t = g->msgDialog;
            p.a = 1;
            p.b = 0;
            p.d = 1;
            p.c = 0;
            p.f = 0;
            p.e = 2;
            p.g = 0;
            if (t && name) {
                FileBuf_Load(&c, (int)D_089BE620);
                int *s = Chunk_Find((int *)&c, name);
                sprintf(p.buf, D_089BE61C, s);
                MsgDialogTask_Request(t, &p);
                FileBuf_Release(&c);
            }
            FileBuf_Dtor((int)&c, 2);
        } else {
            void *v = InstallNotice_Get();
            if (name)
                InstallNotice_Open(v, 0);
        }
    }
    return r;
}
}
