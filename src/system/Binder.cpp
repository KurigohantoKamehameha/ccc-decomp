#include "game/ref.h"
#include "game/addr.h"
#include "game/binder.h"
#include "game/binder_funcs.h"
#include "game/binder_globals.h"
#include "game/dns_funcs.h"
#include "game/heap_funcs.h"
#include "game/install_funcs.h"
#include "game/install_globals.h"
#include "game/libc_funcs.h"
#ifdef CCC_PORT
#include "mod_files.h"
#endif

extern "C" {
extern void func_0897A1B0(int (*)(int), char *);
extern void func_089701E4(int, char *, int, char *, unsigned int *);
extern int func_08973ADC(int, char *, int, char *, void *, unsigned int, unsigned int *);
extern void func_0896F974(Binder *, unsigned int);
extern void func_0896E640(void);
extern int sceKernelDelayThread(unsigned int);
extern int sceKernelCheckCallback(void);
extern int func_08972DA0(Addr, Addr, Addr);
int func_0897AF9C(void *, int, Addr, long long, long long, Addr, long long);
extern int sceUmdGetDriveStat(void);
int func_089717E4(Addr, int *);
int func_08973B44(Addr, int *);
int func_08971000(int, int *);
void func_08970EB4(void *, int);
void func_08970BF0(void *);
}

void Binder_CheckErrorKind(void)
{
    Binder *binder = Binder_Get();
    switch (binder->errorKind) {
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
    Binder *binder = Binder_Get();
    int a = 0;
    int c = 0;
    char *name1 = "disc0:/PSP_GAME/INSDIR/GAME.DNS";
    char *name2 = "disc0:/PSP_GAME/INSDIR/GAME.DNS";
    func_0897A1B0(Dns_SetKey, ".DNS");
    func_089701E4(a, name1, c, name2, &size);
    work = Heap_NewTaggedOrFail(
        Heap_Get(HEAP_GAME), size, 2, 0x10, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_binder.cpp", 0xB0);
    for (;;) {
        if (!func_08973ADC(a, name1, c, name2, work, size, &need))
            break;
    }
    Heap_FreeOrFail(Heap_Get(HEAP_GAME), work);
    size = need;
    binder->work = (Addr)Heap_NewOrFail(
        Heap_Get(HEAP_CRI), size, 3, 0x10, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_binder.cpp", 0xC7);
    binder->workSize = size;
    func_0896F974(binder, size);
}

int Binder_IsSwitching(void)
{
    Binder *binder = Binder_Get();
    int result = 0;
    if (binder->switching != 0)
        result = 1;
    return result;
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

int Binder_GetFileSize(Addr a, Addr b)
{
    Binder *binder = Binder_Get();
    int result = 0;
#ifdef CCC_PORT
    const long long size = ModFiles_GetSize(binder->binder, (const char *)a);
    if (size >= 0) {
        *(long long *)b = size;
        return 0;
    }
#endif
    if (func_08972DA0(binder->binder, a, b))
        result = 1;
    return result;
}

int Binder_LoadFile(void *x, Addr a, long long b, long long c, Addr d, long long e)
{
    int result;
    Binder *binder;
    binder = Binder_Get();
    result = 1;
#ifdef CCC_PORT
    char path[256];
    if (ModFiles_GetPath((const char *)a, path, sizeof(path)))
        return func_0897AF9C(x, 0, (Addr)path, b, c, d, e) != 0;
#endif
    if (binder->bindState && !func_0897AF9C(x, binder->binder, a, b, c, d, e))
        result = 0;
    return result;
}

int Binder_IsDiscReady(void)
{
    int status = sceUmdGetDriveStat();
    if ((status & UMD_READY) && !(status & (UMD_CHANGED | UMD_NOT_PRESENT)))
        return 1;
    return 0;
}

int Binder_CheckLoader(void)
{
    Binder *binder = Binder_Get();
    int result = 0;
    int v;
    int status;
    int busy;
    binder->errorKind = 0;
    func_089717E4(binder->bindId, &status);
    if (status == CRI_BINDER_ERROR)
        binder->errorKind = 2;
    else if (binder->bindState == BINDER_SAVED_DATA) {
        func_08973B44(binder->bindId, &busy);
        if (busy == 0) {
            func_08971000(binder->bindId, &v);
            switch (v) {
            case 0:
                binder->errorKind = 1;
                break;
            case 1:
                binder->errorKind = 1;
                break;
            case 2:
            case 3:
                binder->errorKind = 2;
                break;
            }
        }
    }
    if (binder->errorKind)
        result = 1;
    return result;
}

void Binder_UseSavedData(unsigned char x)
{
    Binder_RequestSwitch(x);
}

template <class T> struct R {
    REF(T) p;

    R(T *q) : p(q) {}
};

void Binder_FallBackToDisc(void)
{
    Binder *binder = Binder_Get();
    void *errorKind = (*(REF(void) *)&binder->errorKind);
    if (errorKind && !binder->errorShown) {
        R<Binder> r(binder);
        int ok = Install_SetMessage((Addr)errorKind, 1);
        binder = r.p;
        if (ok) {
            r.p = binder;
            Binder_CheckErrorKind();
            Binder_RequestSwitch(0);
            r.p->errorShown = 1;
        }
    }
}

int Binder_Unbind(void)
{
    Binder *binder = Binder_Get();
    int result = 0;
    if (binder->bindId) {
        result = criFsBinder_Unbind(binder->bindId);
        if (!result) {
            binder->bindId = 0;
            binder->bindState = BINDER_NONE;
            binder->usesSaved = 0;
        }
    }
    return result;
}

void Binder_RequestSwitch(unsigned char flag)
{
    Binder *binder = Binder_Get();
    if (flag) {
        if (binder->bindState != BINDER_SAVED_DATA) {
            binder->switching = BINDER_SAVED_DATA;
            binder->bindState = BINDER_NONE;
            binder->switchState = binder->usesSaved ? BINDER_SWITCH_REOPEN : BINDER_SWITCH_OPEN;
        }
    } else {
        if (binder->bindState != BINDER_DISC) {
            binder->switching = BINDER_DISC;
            binder->bindState = BINDER_NONE;
            binder->switchState = binder->usesSaved ? BINDER_SWITCH_REOPEN : BINDER_SWITCH_OPEN;
        }
    }
    Binder_WaitSwitch();
}

void Binder_UpdateSwitch(void)
{
    struct Binder *binder = Binder_Get();
    if (!binder->switching)
        return;
    switch (binder->switchState) {
    case BINDER_SWITCH_IDLE:
        break;
    case BINDER_SWITCH_OPEN:
        if (Binder_Unbind() == 0) {
            int result;
            if (binder->switching != BINDER_SAVED_DATA)
                result = Install_OpenDiscDns();
            else
                result = Install_OpenSavedDns();
            if (result == 0) {
                binder->errorShown = 0;
                binder->switchState = BINDER_SWITCH_WAIT;
            }
        }
        break;
    case BINDER_SWITCH_REOPEN:
        if (binder->switching != BINDER_SAVED_DATA)
            func_08970EB4((void *)AS_POINTER(binder->bindId), 2);
        else
            func_08970BF0((void *)AS_POINTER(binder->bindId));
        binder->errorShown = 0;
        binder->switchState = BINDER_SWITCH_WAIT;
        break;
    case BINDER_SWITCH_WAIT:
        if (binder->bindState == BINDER_NONE) {
            int status;
            func_089717E4((Addr)((void *)AS_POINTER(binder->bindId)), &status);
            if (status == CRI_BINDER_COMPLETE) {
                if (binder->switching == BINDER_DISC) {
                    binder->bindState = BINDER_DISC;
                } else if (binder->switching == BINDER_SAVED_DATA) {
                    int tmp;
                    func_08973B44((Addr)((void *)AS_POINTER(binder->bindId)), &tmp);
                    binder->bindState = BINDER_SAVED_DATA;
                    binder->switchState = BINDER_SWITCH_IDLE;
                }
                binder->switching = BINDER_NONE;
                binder->usesSaved = 1;
            } else if (status == CRI_BINDER_ERROR) {
                binder->switchState = !binder->usesSaved ? BINDER_SWITCH_OPEN : BINDER_SWITCH_REOPEN;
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
    g_Binder.bindState = BINDER_NONE;
    g_Binder.switching = BINDER_NONE;
    g_Binder.switchState = BINDER_SWITCH_IDLE;
    g_Binder.usesSaved = 0;
    g_Binder.errorKind = 0;
    g_Binder.errorShown = 0;
    g_Binder.usesNotice = 1;
}
