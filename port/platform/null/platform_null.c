// A platform without window, sound or input. It is the template for a new one and lets the port build anywhere.
#include "../platform.h"

#include <stdio.h>
#include <stdlib.h>

int Platform_Init(int argc, char **argv)
{
    (void)argc;
    (void)argv;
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
    return 1;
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
