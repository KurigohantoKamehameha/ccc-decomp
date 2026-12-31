#include "game/addr.h"
#include "game/install.h"
#include "game/binder.h"
#include "game/binder_funcs.h"
#include "game/chunk_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref.h"
#include "game/install_funcs.h"
#include "game/install_globals.h"
#include "game/install_notice_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/msg_dialog.h"
#include "game/system_dialog.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/utility_status.h"

extern "C" {
extern int func_08970620(int, int, const char *, int, int, int *);
extern int func_08970A00(int, int, const char *, int, const char *, Addr, int, int *);
int sceUtilityGamedataInstallGetStatus(void);
int sceKernelPowerTick(int);
int sceUtilityGamedataInstallShutdownStart(void);
int sceUtilityGamedataInstallUpdate(int);
extern int sceUtilityGamedataInstallInitStart(Install *);
#ifdef CCC_PORT
void MsgDialogTask_Request(void *, MsgDialogInfo);
#else
void MsgDialogTask_Request(void *, MsgDialogInfo *);
#endif
}

int Install_SetMessage(Addr name, unsigned char off)
{
    Binder *binder = Binder_Get();
    SystemDialog *systemDialog = g_SystemDialog;
    int result = 0;
    if (!SystemDialog_IsBusy(systemDialog)) {
        binder->usesNotice = off;
        result = 1;
        if (!off) {
            MsgDialogInfo p;
            FileRef c;
            void *msgDialog;
            FileBuf_Ctor(&c);
            msgDialog = systemDialog->msgDialog;
            p.hasMessage = 1;
            p.error = 0;
            p.hasSound = 1;
            p.isNormal = 0;
            p.canCancel = 0;
            p.buttonType = MSG_BUTTONS_OK;
            p.defaultButton = 0;
            if (msgDialog && name) {
                FileBuf_Load(&c, (Addr) "interface/cmn/install.bin");
                int *text = (int *)Chunk_Find((int *)&c, name);
                sprintf(p.message, "%s", text);
#ifdef CCC_PORT
                MsgDialogTask_Request(msgDialog, p);
#else
                MsgDialogTask_Request(msgDialog, &p);
#endif
                FileBuf_Release((FileBuffer *)&c);
            }
            FileBuf_Dtor((Addr)&c, 2);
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
    const char *name = "disc0:/PSP_GAME/INSDIR/GAME.DNS";
    int result = -1;
    if (binder->bindState != BINDER_DISC)
        result = func_08970620(binder->binder, 0, name, binder->work, binder->workSize, &binder->bindId);
    return result;
}

int Install_OpenSavedDns(void)
{
    Binder *binder = Binder_Get();
    const char *path = "ms0:/psp/SAVEDATA/NPJH50505USERID/GAME.DNS";
    const char *name = "disc0:/PSP_GAME/INSDIR/GAME.DNS";
    int z0 = 0;
    int z1 = 0;
    int result = -1;
    if (binder->bindState != BINDER_SAVED_DATA)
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
        if (!(((Addr)install->entries) == 0)) {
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
    case UTILITY_STARTING:
        break;
    case UTILITY_NONE:
    case UTILITY_RUNNING:
    case UTILITY_QUIT:
    case UTILITY_FINISHED:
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
    case UTILITY_STARTING:
        break;
    case UTILITY_QUIT:
        sceUtilityGamedataInstallShutdownStart();
        break;
    case UTILITY_NONE:
    case UTILITY_FINISHED:
        break;
    case UTILITY_RUNNING:
        sceUtilityGamedataInstallUpdate(2);
        break;
    }
}

int Install_QueryStatus(Install *install, int status)
{
    return sceUtilityGamedataInstallGetStatus();
}

int Install_GetResult(Install *install)
{
    return install->result;
}

int Install_Start(Install *install)
{
    int result = sceUtilityGamedataInstallInitStart(install);
    if (result != 0) {
        return 0;
    }
    install->status = 0;
    return 0x1;
}

void Install_SetTitleId(Addr install, Addr titleId)
{
    if (titleId != 0) {
        memcpy((void *)(install + 0x34), (const void *)titleId, strlen((const char *)titleId));
    }
}

void Install_SetDirName(Addr install, Addr dirName)
{
    if (dirName != 0) {
        memcpy((void *)(install + 0x44), (const void *)dirName, strlen((const char *)dirName));
    }
}

void Install_SetTitle(Addr install, Addr title)
{
    if (title != 0) {
        memcpy((void *)(install + 0x58), (const void *)title, strlen((const char *)title));
    }
}

void Install_SetSaveTitle(Addr install, Addr saveTitle)
{
    if (saveTitle != 0) {
        memcpy((void *)(install + 0xD8), (const void *)saveTitle, strlen((const char *)saveTitle));
    }
}

void Install_SetDetail(Addr install, Addr detail)
{
    if (detail != 0) {
        memcpy((void *)(install + 0x158), (const void *)detail, strlen((const char *)detail));
    }
}

void Install_SetParentalLevel(Install *install, int level)
{
    install->parentalLevel = (level & 0xFFFF);
}

int Install_IsInstalled(Install *install)
{
    if (install->status < 0)
        return 0;
    if (Install_QueryStatus(install, install->status) != 0)
        return 0;
    return 1;
}
