// A platform without window, sound or input, for tests and as the template for a new one.
// Its clock only moves when the game waits, so a run is the same every time and as fast as the machine allows.
#include "../platform.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint64_t s_Time;
static int s_FramesLeft = -1;

int Platform_Init(int argc, char **argv)
{
    int i;
    for (i = 1; i + 1 < argc; i++) {
        if (!strcmp(argv[i], "--frames"))
            s_FramesLeft = atoi(argv[i + 1]);
    }
    return 1;
}

void Platform_Shutdown(void)
{
}

void Platform_Log(const char *text)
{
    fprintf(stderr, "%s\n", text);
}

void Platform_Fatal(const char *text)
{
    Platform_Log(text);
    abort();
}

int Platform_PumpEvents(void)
{
    if (s_FramesLeft > 0)
        s_FramesLeft--;
    return s_FramesLeft != 0;
}

uint64_t Platform_GetMicroseconds(void)
{
    return ++s_Time;
}

void Platform_Sleep(uint32_t microseconds)
{
    s_Time += microseconds;
}

void Platform_GetLocalDate(PlatformDate *date)
{
    date->year = 2013;
    date->month = 3;
    date->day = 28;
    date->hour = 12;
    date->minute = 0;
    date->second = (int)(s_Time / 1000000) % 60;
}

void Platform_GetDrawableSize(int *width, int *height)
{
    *width = 480;
    *height = 272;
}

void Platform_Present(void)
{
}

void Platform_ReadPad(PlatformPad *pad)
{
    pad->buttons = 0;
    pad->stickX = 128;
    pad->stickY = 128;
}

int Platform_OpenAudio(void)
{
    return 0;
}

void Platform_WriteAudio(const int16_t *samples, int frames)
{
    (void)samples;
    (void)frames;
}
