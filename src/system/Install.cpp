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
    int result = 0;
    if (!SystemDialog_IsBusy(systemDialog)) {
        binder->usesNotice = off;
        result = 1;
        if (!off) {
            P p;
            C c;
            void *msgDialog;
            FileBuf_Ctor((FileRef *)&c);
            msgDialog = systemDialog->msgDialog;
            p.a = 1;
            p.b = 0;
            p.d = 1;
            p.c = 0;
            p.f = 0;
            p.e = 2;
            p.g = 0;
            if (msgDialog && name) {
                FileBuf_Load((FileRef *)&c, (int)D_089BE620);
                int *text = (int *)Chunk_Find((int *)&c, name);
                sprintf(p.buf, D_089BE61C, text);
                MsgDialogTask_Request(msgDialog, &p);
                FileBuf_Release((FileBuffer *)&c);
            }
            FileBuf_Dtor((int)&c, 2);
        } else {
            void *notice = (void *)InstallNotice_Get();
            if (name)
                InstallNotice_Open((InstallNotice *)notice, 0);
        }
    }
    return result;
}

int Install_OpenDiscDns(void)
{
    Binder *binder = Binder_Get();
    const char *name = D_089BE5C0;
    int result = -1;
    if (binder->bindState != 1)
        result = func_08970620(binder->binder, 0, name, binder->work, binder->workSize, &binder->bindId);
    return result;
}

int Install_OpenSavedDns(void)
{
    Binder *binder = Binder_Get();
    const char *path = D_089BE63C;
    const char *name = D_089BE5C0;
    int z0 = 0;
    int z1 = 0;
    int result = -1;
    if (binder->bindState != 2)
        result = func_08970A00(binder->binder, z0, path, z1, name, binder->work, binder->workSize, &binder->bindId);
    return result;
}

typedef struct InstallEntry {
    signed char b[13];
    unsigned char d;
    signed char e[2];
} InstallEntry;

extern "C" {
Install *Install_Init(Install *install, InstallEntry *src, int count)
{
    int i;
    install->entries = 0;
    install->entryCount = 0;
    install->status = -1;
    if (count > 0 && (install->entries = Mem_NewArray(count * sizeof(InstallEntry))) != 0) {
        install->entryCount = count;
        for (i = 0; i < count; i++)
            ((InstallEntry *)install->entries)[i] = src[i];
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
    install->currentFile = ((InstallEntry *)install->entries);
    install->currentIndex = install->entryCount;
    return install;
}
}

void Install_Dtor(Install *install, int flag)
{
    if (!(install == 0)) {
        if (!(((int)install->entries) == 0)) {
            Mem_FreeHeap3(install->entries);
            install->entries = (void *)0;
        }
        if (!((flag & 0x1) == 0)) {
            Mem_Free(install);
        }
    }
}

void Install_GetStatus(Install *install)
{
    int status;
    if (install->status < 0)
        return;
    status = sceUtilityGamedataInstallGetStatus();
    sceKernelPowerTick(6);
    if (install->active == 0)
        return;
    switch (status) {
    case 1:
        break;
    case 0:
    case 2:
    case 3:
    case 4:
        return;
    }
}

void Install_Update(Install *install)
{
    int status;
    if (install->status < 0)
        return;
    status = sceUtilityGamedataInstallGetStatus();
    sceKernelPowerTick(6);
    if (install->active == 0)
        return;
    switch (status) {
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

int Install_Start(Install *install)
{
    int result = sceUtilityGamedataInstallInitStart();
    if (result != 0) {
        return 0;
    }
    install->status = 0;
    return 0x1;
}

void Install_SetTitleId(int install, int titleId)
{
    if (titleId != 0) {
        memcpy((void *)(install + 0x34), (const void *)titleId, strlen((const char *)titleId));
    }
}

void Install_SetDirName(int install, int dirName)
{
    if (dirName != 0) {
        memcpy((void *)(install + 0x44), (const void *)dirName, strlen((const char *)dirName));
    }
}

void Install_SetTitle(int install, int title)
{
    if (title != 0) {
        memcpy((void *)(install + 0x58), (const void *)title, strlen((const char *)title));
    }
}

void Install_SetSaveTitle(int install, int saveTitle)
{
    if (saveTitle != 0) {
        memcpy((void *)(install + 0xD8), (const void *)saveTitle, strlen((const char *)saveTitle));
    }
}

void Install_SetDetail(int install, int detail)
{
    if (detail != 0) {
        memcpy((void *)(install + 0x158), (const void *)detail, strlen((const char *)detail));
    }
}

void Install_SetParentalLevel(Install *install, int level)
{
    install->parentalLevel = (level & 0xFFFF);
}
