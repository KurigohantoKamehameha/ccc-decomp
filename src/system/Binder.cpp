#include "game/binder.h"
#include "game/binder_funcs.h"
#include "game/binder_globals.h"
#include "game/dns_funcs.h"
#include "game/heap_funcs.h"
#include "game/install_funcs.h"
#include "game/install_globals.h"
#include "game/libc_funcs.h"

extern "C" {
extern char D_089BE5E0[];
extern char D_089BE5E8[];
extern void func_0897A1B0(int (*)(int), char *);
extern void func_089701E4(int, char *, int, char *, unsigned int *);
extern int func_08973ADC(int, char *, int, char *, void *, unsigned int, unsigned int *);
extern void func_0896F974(Binder *, unsigned int);
extern void func_0896E640(void);
extern int sceKernelDelayThread(unsigned int);
extern int sceKernelCheckCallback(void);
extern int func_08972DA0(int, int, int);
int func_0897AF9C(void *, int, int, long long, long long, int, long long);
extern int sceUmdGetDriveStat(void);
int func_089717E4(int, int *);
int func_08973B44(int, int *);
int func_08971000(int, int *);
void func_08970EB4(void *, int);
void func_08970BF0(void *);
}

void Binder_CheckErrorKind(void)
{
    Binder *g = Binder_Get();
    switch (g->errorKind) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
}

Binder *Binder_Get(void)
{
    return &g_Binder;
}

void Binder_Init(void)
{
    unsigned int size;
    unsigned int need;
    void *work;
    Binder *b = Binder_Get();
    int a = 0;
    int c = 0;
    char *n1 = D_089BE5C0;
    char *n2 = D_089BE5C0;
    func_0897A1B0(Dns_SetKey, D_089BE5E0);
    func_089701E4(a, n1, c, n2, &size);
    work = Heap_NewTaggedOrFail(Heap_Get(3), size, 2, 0x10, D_089BE5E8, 0xB0);
    for (;;) {
        if (!func_08973ADC(a, n1, c, n2, work, size, &need))
            break;
    }
    Heap_FreeOrFail(Heap_Get(3), work);
    size = need;
    b->work = (int)Heap_NewOrFail(Heap_Get(6), size, 3, 0x10, D_089BE5E8, 0xC7);
    b->workSize = size;
    func_0896F974(b, size);
}

int Binder_IsSwitching(void)
{
    Binder *g = Binder_Get();
    int r = 0;
    if (g->switching != 0)
        r = 1;
    return r;
}

void Binder_WaitSwitch(void)
{
    for (;;) {
        Binder_UpdateSwitch();
        if (!Binder_IsSwitching())
            break;
        func_0896E640();
        sceKernelDelayThread(1000);
        sceKernelCheckCallback();
    }
}

int Binder_GetFileSize(int a, int b)
{
    Binder *g = Binder_Get();
    int r = 0;
    if (func_08972DA0(g->binder, a, b))
        r = 1;
    return r;
}

int Binder_LoadFile(void *x, int a, long long b, long long c, int d, long long e)
{
    int r;
    Binder *t;
    t = Binder_Get();
    r = 1;
    if (t->bindState && !func_0897AF9C(x, t->binder, a, b, c, d, e))
        r = 0;
    return r;
}

int Binder_IsDiscReady(void)
{
    int st = sceUmdGetDriveStat();
    if ((st & 0x20) && !(st & 5))
        return 1;
    return 0;
}

int Binder_CheckLoader(void)
{
    Binder *s = Binder_Get();
    int r = 0;
    int v;
    int st;
    int busy;
    s->errorKind = 0;
    func_089717E4(s->bindId, &st);
    if (st == 6)
        s->errorKind = 2;
    else if (s->bindState == 2) {
        func_08973B44(s->bindId, &busy);
        if (busy == 0) {
            func_08971000(s->bindId, &v);
            switch (v) {
            case 0:
                s->errorKind = 1;
                break;
            case 1:
                s->errorKind = 1;
                break;
            case 2:
            case 3:
                s->errorKind = 2;
                break;
            }
        }
    }
    if (s->errorKind)
        r = 1;
    return r;
}

void Binder_UseSavedData(unsigned char x)
{
    Binder_RequestSwitch(x);
}

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

void Binder_FallBackToDisc(void)
{
    Binder *x = Binder_Get();
    void *h = (*(void **)&x->errorKind);
    if (h && !x->errorShown) {
        R<Binder> r(x);
        int ok = Install_SetMessage((int)h, 1);
        x = r.p;
        if (ok) {
            r.p = x;
            Binder_CheckErrorKind();
            Binder_RequestSwitch(0);
            r.p->errorShown = 1;
        }
    }
}

int Binder_Unbind(void)
{
    Binder *g = Binder_Get();
    int r = 0;
    if (g->bindId) {
        r = criFsBinder_Unbind(g->bindId);
        if (!r) {
            g->bindId = 0;
            g->bindState = 0;
            g->usesSaved = 0;
        }
    }
    return r;
}

void Binder_RequestSwitch(unsigned char flag)
{
    Binder *g = Binder_Get();
    if (flag) {
        if (g->bindState != 2) {
            g->switching = 2;
            g->bindState = 0;
            g->switchState = g->usesSaved ? 2 : 1;
        }
    } else {
        if (g->bindState != 1) {
            g->switching = 1;
            g->bindState = 0;
            g->switchState = g->usesSaved ? 2 : 1;
        }
    }
    Binder_WaitSwitch();
}

void Binder_UpdateSwitch(void)
{
    struct Binder *s = Binder_Get();
    if (!s->switching)
        return;
    switch (s->switchState) {
    case 0:
        break;
    case 1:
        if (Binder_Unbind() == 0) {
            int r;
            if (s->switching != 2)
                r = Install_OpenDiscDns();
            else
                r = Install_OpenSavedDns();
            if (r == 0) {
                s->errorShown = 0;
                s->switchState = 3;
            }
        }
        break;
    case 2:
        if (s->switching != 2)
            func_08970EB4((void *)s->bindId, 2);
        else
            func_08970BF0((void *)s->bindId);
        s->errorShown = 0;
        s->switchState = 3;
        break;
    case 3:
        if (s->bindState == 0) {
            int st;
            func_089717E4((int)((void *)s->bindId), &st);
            if (st == 2) {
                if (s->switching == 1) {
                    s->bindState = 1;
                } else if (s->switching == 2) {
                    int tmp;
                    func_08973B44((int)((void *)s->bindId), &tmp);
                    s->bindState = 2;
                    s->switchState = 0;
                }
                s->switching = 0;
                s->usesSaved = 1;
            } else if (st == 6) {
                s->switchState = !s->usesSaved ? 1 : 2;
            }
        }
        break;
    }
}

void Binder_InitGlobal(void)
{
    g_Binder.binder = 0;
    g_Binder.work = 0;
    g_Binder.workSize = 0;
    g_Binder.bindId = 0;
    g_Binder.f10 = 0;
    g_Binder.bindState = 0;
    g_Binder.switching = 0;
    g_Binder.switchState = 0;
    g_Binder.usesSaved = 0;
    g_Binder.errorKind = 0;
    g_Binder.errorShown = 0;
    g_Binder.usesNotice = 1;
}
