#include "game/install.h"
#include "game/binder.h"
#include "game/binder_funcs.h"
#include "game/chunk_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/install_funcs.h"
#include "game/install_globals.h"
#include "game/install_notice_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/system_dialog.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"

extern "C" {
extern char D_089BE620[];
extern char D_089BE61C[];
extern int func_08970620(int, int, const char *, int, int, int *);
extern char D_089BE63C[1];
extern int func_08970A00(int, int, const char *, int, const char *, int, int, int *);
int sceUtilityGamedataInstallGetStatus(void);
int sceKernelPowerTick(int);
int sceUtilityGamedataInstallShutdownStart(void);
int sceUtilityGamedataInstallUpdate(int);
extern int sceUtilityGamedataInstallInitStart();
}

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

extern "C" {
void MsgDialogTask_Request(void *, P *);
}

int Install_SetMessage(int name, unsigned char off)
{
    Binder *binder = Binder_Get();
    SystemDialog *systemDialog = g_SystemDialog;
    int r = 0;
    if (!SystemDialog_IsBusy(systemDialog)) {
        binder->usesNotice = off;
        r = 1;
        if (!off) {
            P p;
            C c;
            void *t;
            FileBuf_Ctor((FileRef *)&c);
            t = systemDialog->msgDialog;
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

int Install_OpenDiscDns(void)
{
    Binder *binder = Binder_Get();
    const char *s = D_089BE5C0;
    int r = -1;
    if (binder->bindState != 1)
        r = func_08970620(binder->binder, 0, s, binder->work, binder->workSize, &binder->bindId);
    return r;
}

int Install_OpenSavedDns(void)
{
    Binder *binder = Binder_Get();
    const char *t = D_089BE63C;
    const char *s = D_089BE5C0;
    int z0 = 0;
    int z1 = 0;
    int r = -1;
    if (binder->bindState != 2)
        r = func_08970A00(binder->binder, z0, t, z1, s, binder->work, binder->workSize, &binder->bindId);
    return r;
}

typedef struct unsignedchar {
    signed char b[13];
    unsigned char d;
    signed char e[2];
} unsignedchar;

extern "C" {
Install *Install_Init(Install *install, unsignedchar *src, int n)
{
    int i;
    install->entries = 0;
    install->entryCount = 0;
    install->status = -1;
    if (n > 0 && (install->entries = Mem_NewArray(n * sizeof(unsignedchar))) != 0) {
        install->entryCount = n;
        for (i = 0; i < n; i++)
            ((unsignedchar *)install->entries)[i] = src[i];
    }
    {
        int size = 0x598;
        memset(install, 0, 0x598);
        install->size = size;
    }
    install->language = 0;
    install->buttonSwap = 0;
    install->graphicsThread = 0x12;
    install->accessThread = 0x14;
    install->fontThread = 0x13;
    install->soundThread = 0x11;
    install->active = 1;
    install->currentFile = ((unsignedchar *)install->entries);
    install->currentIndex = install->entryCount;
    return install;
}
}

void Install_Dtor(Install *p0, int p1)
{
    if (!(p0 == 0)) {
        if (!(((int)p0->entries) == 0)) {
            Mem_FreeHeap3(p0->entries);
            p0->entries = (void *)(0);
        }
        if (!((p1 & 0x1) == 0)) {
            Mem_Free(p0);
        }
    }
}

void Install_GetStatus(Install *in)
{
    int st;
    if (in->status < 0)
        return;
    st = sceUtilityGamedataInstallGetStatus();
    sceKernelPowerTick(6);
    if (in->active == 0)
        return;
    switch (st) {
    case 1:
        break;
    case 0:
    case 2:
    case 3:
    case 4:
        return;
    }
}

void Install_Update(Install *in)
{
    int st;
    if (in->status < 0)
        return;
    st = sceUtilityGamedataInstallGetStatus();
    sceKernelPowerTick(6);
    if (in->active == 0)
        return;
    switch (st) {
    case 1:
        break;
    case 3:
        sceUtilityGamedataInstallShutdownStart();
        break;
    case 0:
    case 4:
        break;
    case 2:
        sceUtilityGamedataInstallUpdate(2);
        break;
    }
}

int Install_QueryStatus(Install *install, int b, int c, int d)
{
    return sceUtilityGamedataInstallGetStatus();
}

int Install_GetResult(Install *install)
{
    return install->result;
}

int Install_Start(Install *p0)
{
    int r0 = sceUtilityGamedataInstallInitStart();
    if (r0 != 0) {
        return 0;
    }
    p0->status = 0;
    return 0x1;
}

void Install_SetTitleId(int arg0, int arg1)
{
    if (arg1 != 0) {
        memcpy((void *)(arg0 + 0x34), (const void *)arg1, strlen((const char *)arg1));
    }
}

void Install_SetDirName(int arg0, int arg1)
{
    if (arg1 != 0) {
        memcpy((void *)(arg0 + 0x44), (const void *)arg1, strlen((const char *)arg1));
    }
}

void Install_SetTitle(int arg0, int arg1)
{
    if (arg1 != 0) {
        memcpy((void *)(arg0 + 0x58), (const void *)arg1, strlen((const char *)arg1));
    }
}

void Install_SetSaveTitle(int arg0, int arg1)
{
    if (arg1 != 0) {
        memcpy((void *)(arg0 + 0xD8), (const void *)arg1, strlen((const char *)arg1));
    }
}

void Install_SetDetail(int arg0, int arg1)
{
    if (arg1 != 0) {
        memcpy((void *)(arg0 + 0x158), (const void *)arg1, strlen((const char *)arg1));
    }
}

void Install_SetParentalLevel(Install *p0, int p1)
{
    p0->parentalLevel = (p1 & 0xFFFF);
}
