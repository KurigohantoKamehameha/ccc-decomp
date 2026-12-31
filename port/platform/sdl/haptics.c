#include "haptics.h"

#include "../../settings.h"
#include "../common/haptic_mix.h"

#define NAME "DualSense"
// Older systems only show this one. The gamepad of the PlayStation 4 has it too, but fewer channels.
#define OLD_NAME "Wireless Controller"
// In milliseconds
#define SEARCH_TIME 2000
#define FRAME (HAPTIC_CHANNELS * (int)sizeof(float))
#define MOST_FRAMES 1024
#define LEAST_QUEUE (HAPTIC_RATE / 200)
#define WANTED_QUEUE (HAPTIC_RATE / 25)
#define LONGEST_QUEUE (HAPTIC_RATE / 10)

// The game writes from another thread than the one that opens and closes.
static SDL_Mutex *s_Lock;
static SDL_AudioStream *s_Stream;
static SDL_Gamepad *s_Gamepad;
static HapticMix s_Mix;
static Uint64 s_SearchedAt;

static int IsHands(SDL_AudioDeviceID device)
{
    const char *name = SDL_GetAudioDeviceName(device);
    SDL_AudioSpec spec;
    if (!name || (!SDL_strcasestr(name, NAME) && !SDL_strcasestr(name, OLD_NAME)))
        return 0;
    return SDL_GetAudioDeviceFormat(device, &spec, 0) && spec.channels == HAPTIC_CHANNELS;
}

static SDL_AudioDeviceID FindHands(void)
{
    SDL_AudioDeviceID found = 0;
    int count = 0;
    SDL_AudioDeviceID *devices = SDL_GetAudioPlaybackDevices(&count);
    int i;
    for (i = 0; devices && i < count && !found; i++)
        found = IsHands(devices[i]) ? devices[i] : 0;
    SDL_free(devices);
    return found;
}

static void Open(void)
{
    const SDL_AudioSpec sound = {SDL_AUDIO_F32, HAPTIC_CHANNELS, HAPTIC_RATE};
    const SDL_AudioDeviceID device = FindHands();
    SDL_AudioStream *stream = device ? SDL_OpenAudioDeviceStream(device, &sound, 0, 0) : 0;
    if (!stream)
        return;
    SDL_ResumeAudioStreamDevice(stream);
    // Motors that still run would keep the hands silent.
    SDL_RumbleGamepad(s_Gamepad, 0, 0, 0);
    SDL_LockMutex(s_Lock);
    SDL_zero(s_Mix);
    s_Stream = stream;
    SDL_UnlockMutex(s_Lock);
}

void Haptics_Close(void)
{
    SDL_AudioStream *stream;
    SDL_LockMutex(s_Lock);
    stream = s_Stream;
    s_Stream = 0;
    SDL_UnlockMutex(s_Lock);
    SDL_DestroyAudioStream(stream);
}

void Haptics_Update(SDL_Gamepad *gamepad)
{
    const int isWanted = gamepad && Settings_Get(SETTING_HAPTICS) && SDL_GetRealGamepadType(gamepad) == SDL_GAMEPAD_TYPE_PS5 &&
        SDL_GetGamepadConnectionState(gamepad) != SDL_JOYSTICK_CONNECTION_WIRELESS;
    const Uint64 now = SDL_GetTicks();
    if (!s_Lock)
        s_Lock = SDL_CreateMutex();
    if (gamepad != s_Gamepad)
        s_SearchedAt = 0;
    // A device that was pulled out leaves its stream behind without one.
    if (s_Stream && (!isWanted || gamepad != s_Gamepad || !SDL_GetAudioStreamDevice(s_Stream)))
        Haptics_Close();
    s_Gamepad = gamepad;
    // The sound device appears a moment after the gamepad.
    if (s_Stream || !isWanted || (s_SearchedAt && now - s_SearchedAt < SEARCH_TIME))
        return;
    s_SearchedAt = now;
    Open();
}

int Haptics_Shake(float strength, int milliseconds)
{
    int isPlayed;
    SDL_LockMutex(s_Lock);
    isPlayed = s_Stream != 0;
    if (isPlayed)
        HapticMix_Shake(&s_Mix, strength, milliseconds);
    SDL_UnlockMutex(s_Lock);
    return isPlayed;
}

void Haptics_Write(const int16_t *effects, int frames, float strength)
{
    static const float silence[WANTED_QUEUE * HAPTIC_CHANNELS];
    static float samples[MOST_FRAMES * HAPTIC_CHANNELS];
    int queued;
    SDL_LockMutex(s_Lock);
    queued = s_Stream ? SDL_GetAudioStreamQueued(s_Stream) / FRAME : LONGEST_QUEUE;
    if (s_Stream && queued < LEAST_QUEUE && queued + frames < WANTED_QUEUE)
        SDL_PutAudioStreamData(s_Stream, silence, (WANTED_QUEUE - queued - frames) * FRAME);
    while (frames > 0 && queued < LONGEST_QUEUE) {
        const int count = SDL_min(frames, MOST_FRAMES);
        HapticMix_Run(&s_Mix, effects, count, strength, samples);
        SDL_PutAudioStreamData(s_Stream, samples, count * FRAME);
        effects += count * 2;
        frames -= count;
        queued += count;
    }
    SDL_UnlockMutex(s_Lock);
}
