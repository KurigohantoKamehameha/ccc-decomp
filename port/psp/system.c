// Display timing, input, clock and the small services around them.
#include "../platform/platform.h"
#include "kernel.h"

#include <string.h>

#define VBLANK_LENGTH 731

float sceDisplayGetFramePerSec(void)
{
    return 59.940059f;
}

int sceDisplayGetVcount(void)
{
    Kernel_Enter();
    return Kernel_GetVblankCount();
}

int sceDisplayIsVblank(void)
{
    Kernel_Enter();
    return Kernel_GetTime() % VBLANK_MICROSECONDS < VBLANK_LENGTH;
}

int sceDisplayWaitVblankStart(void)
{
    Kernel_WaitVblank(0);
    return 0;
}

int sceDisplayWaitVblankStartCB(void)
{
    Kernel_WaitVblank(1);
    return 0;
}

typedef struct PadData {
    unsigned int time;
    unsigned int buttons;
    unsigned char stickX;
    unsigned char stickY;
    unsigned char unused[6];
} PadData;

// Waits for the next sample when the last one has been read. The PSP takes one per vblank.
int sceCtrlReadBufferPositive(PadData *data, int count)
{
    static int lastSample = -1;
    PlatformPad pad;
    Kernel_Enter();
    if (lastSample == Kernel_GetVblankCount())
        Kernel_WaitVblank(0);
    lastSample = Kernel_GetVblankCount();
    Platform_ReadPad(&pad);
    memset(data, 0, count * sizeof(*data));
    data->time = (unsigned int)Kernel_GetTime();
    data->buttons = pad.buttons;
    data->stickX = pad.stickX;
    data->stickY = pad.stickY;
    return 1;
}

int sceCtrlSetSamplingCycle(int cycle)
{
    (void)cycle;
    return 0;
}

int sceCtrlSetSamplingMode(int mode)
{
    (void)mode;
    return 0;
}

typedef struct PspDate {
    unsigned short year, month, day, hour, minute, second;
    unsigned int microsecond;
} PspDate;

int sceRtcGetCurrentClockLocalTime(PspDate *out)
{
    PlatformDate date;
    Platform_GetLocalDate(&date);
    out->year = date.year;
    out->month = date.month;
    out->day = date.day;
    out->hour = date.hour;
    out->minute = date.minute;
    out->second = date.second;
    out->microsecond = (unsigned int)(Kernel_GetTime() % 1000000);
    return 0;
}

int sceImposeSetLanguageMode(int language, int button)
{
    (void)language;
    (void)button;
    return 0;
}

int scePowerRegisterCallback(int slot, int callback)
{
    (void)callback;
    return slot < 0 ? 0 : slot;
}

int scePowerSetClockFrequency630(int cpu, int ram, int bus)
{
    (void)cpu;
    (void)ram;
    (void)bus;
    return 0;
}

int sceKernelPowerTick(int type)
{
    (void)type;
    return 0;
}

int sceUtilityLoadModule(int module)
{
    (void)module;
    return 0;
}

int sceUtilityUnloadModule(int module)
{
    (void)module;
    return 0;
}

int sceKernelSetCompiledSdkVersion606(int version)
{
    (void)version;
    return 0;
}

int sceKernelSetCompilerVersion(int version)
{
    (void)version;
    return 0;
}
