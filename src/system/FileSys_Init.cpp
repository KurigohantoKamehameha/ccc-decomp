#include "game/binder_funcs.h"
#include "game/file_funcs.h"
#include "game/file_sys_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/file_globals.h"
#include "game/obj_file_globals.h"

extern "C" {
typedef struct FsConfig {
    int threadModel, numBinders, numLoaders, numGroupLoaders, numStdioHandles, numInstallers, maxBinds, maxFiles,
        maxPath;
} FsConfig;

extern void *g_FileSysWork;
extern int g_PowerCallbackId;
int sceUmdCheckMedium(void);
int sceUmdWaitDriveStatCB(int, int);
int sceUmdActivate(int, const char *);
int scePowerRegisterCallback(int, int);
void func_089848B0(void *);
int func_0896DDD4(FsConfig *, int *);
int func_0896DF80(FsConfig *, void *, int);
int func_08979D34(void);
int func_0897AA14(int *);

void FileSys_Init(void)
{
    FsConfig config;
    int size;
    if (sceUmdCheckMedium() == 0)
        sceUmdWaitDriveStatCB(2, 0);
    sceUmdActivate(1, "disc0:");
    sceUmdWaitDriveStatCB(0x20, 0);
    func_089848B0(File_DecodeText);
    memset(&config, 0, sizeof(config));
    config.threadModel = 0;
    config.numBinders = 2;
    config.numLoaders = 4;
    config.numGroupLoaders = 2;
    config.numStdioHandles = 4;
    config.maxBinds = 2;
    config.maxFiles = 4;
    config.maxPath = 0x80;
    func_0896DDD4(&config, &size);
    g_FileSysWork =
        Heap_NewOrFail(Heap_Get(3), size, 3, 0x10, "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objf.cpp", 0x6C);
    func_0896DF80(&config, g_FileSysWork, size);
    g_PowerCallbackId = scePowerRegisterCallback(-1, func_08979D34());
    Binder_Init();
    Binder_UseSavedData(1);
    Binder_WaitSwitch();
    Binder_UseSavedData(0);
    func_0897AA14(&g_FileLoader);
}
}
