#include "sound_device.h"

#define CHECK_START 2166136261u
#define CHECK_STEP 16777619u

static int MakeNumber(const char *name)
{
    Uint32 number = CHECK_START;
    while (*name)
        number = (number ^ (Uint8)*name++) * CHECK_STEP;
    // 0 stands for the default one.
    return (number & 0x7FFFFFFF) | 1;
}

static const char *GetName(SDL_AudioDeviceID device)
{
    const char *name = SDL_GetAudioDeviceName(device);
    return name ? name : "?";
}

SDL_AudioDeviceID Sound_FindDevice(int wanted)
{
    SDL_AudioDeviceID found = SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK;
    int count = 0;
    SDL_AudioDeviceID *devices = wanted ? SDL_GetAudioPlaybackDevices(&count) : 0;
    int i;
    for (i = 0; devices && i < count; i++) {
        if (MakeNumber(GetName(devices[i])) == wanted)
            found = devices[i];
    }
    SDL_free(devices);
    return found;
}

int Sound_GetDeviceChoice(int index, int *value, char *name, int size)
{
    int count = 0;
    SDL_AudioDeviceID *devices = SDL_GetAudioPlaybackDevices(&count);
    const int isThere = devices && index < count;
    if (isThere) {
        *value = MakeNumber(GetName(devices[index]));
        SDL_strlcpy(name, GetName(devices[index]), size);
    }
    SDL_free(devices);
    return isThere;
}
