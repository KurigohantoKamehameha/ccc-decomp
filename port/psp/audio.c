// Sound channels. Each buffer gets its place on a common timeline; what lies in the past goes to the platform.
#include "../platform/platform.h"
#include "kernel.h"
#include "sas.h"

#include <string.h>

#define CHANNELS 8
#define SAMPLE_RATE 44100
#define TIMELINE 0x10000
#define VOLUME_ONE 0x8000
// Buffers may come this late and still sound without a gap.
#define DELAY 1024
#define FORMAT_MONO 0x10
// Fast-forward is silent. The sound goes in 512 samples and comes back in 8192, so that nothing clicks.
#define FULL_VOLUME 8192
#define FADE_STEP 16
// It stays silent for a moment longer, or every gap between two scenes would be a short burst of sound.
#define HOLD 11025
#define ERROR_NO_CHANNEL ((int)0x80260005)

// Positions count samples since the start of the game.
typedef struct Channel {
    int used;
    int samples;
    int format;
    int64_t start;
    int64_t end;
} Channel;

static Channel s_Channels[CHANNELS];
static int s_Mix[TIMELINE][2];
// Only the sound effects in it, for gamepads that let hands feel them
static int16_t s_Effects[TIMELINE][2];
static int64_t s_Played;

static int64_t GetNow(void)
{
    return (int64_t)(Kernel_GetTime() * SAMPLE_RATE / 1000000);
}

static uint64_t GetTimeOf(int64_t position)
{
    return ((uint64_t)position * 1000000 + SAMPLE_RATE - 1) / SAMPLE_RATE;
}

static int16_t Limit(int value)
{
    return value < -32768 ? -32768 : value > 32767 ? 32767 : value;
}

static int GetVolume(int speed)
{
    static int volume = FULL_VOLUME, hold;
    if (speed > 1)
        hold = HOLD;
    else if (hold)
        hold--;
    if (hold)
        volume = volume > FADE_STEP ? volume - FADE_STEP : 0;
    else if (volume < FULL_VOLUME)
        volume++;
    return volume;
}

void Audio_Play(void)
{
    static int16_t samples[TIMELINE][2], effects[TIMELINE][2];
    const int speed = Kernel_GetSpeed();
    int64_t end = GetNow() - DELAY;
    int count = 0;
    while (s_Played < end && count < TIMELINE) {
        const int at = (int)(s_Played++ & (TIMELINE - 1));
        const int volume = GetVolume(speed);
        int *mix = s_Mix[at];
        samples[count][0] = (int16_t)(Limit(mix[0]) * volume / FULL_VOLUME);
        samples[count][1] = (int16_t)(Limit(mix[1]) * volume / FULL_VOLUME);
        effects[count][0] = (int16_t)(s_Effects[at][0] * volume / FULL_VOLUME);
        effects[count][1] = (int16_t)(s_Effects[at][1] * volume / FULL_VOLUME);
        mix[0] = mix[1] = s_Effects[at][0] = s_Effects[at][1] = 0;
        // There is only time for a part of the silence.
        if (volume || s_Played % speed == 0)
            count++;
    }
    if (count)
        Platform_WriteAudio(samples[0], effects[0], count);
}

int sceAudioChReserve(int channel, int samples, int format)
{
    if (channel < 0) {
        for (channel = CHANNELS - 1; channel >= 0 && s_Channels[channel].used; channel--) {
        }
    }
    if (channel < 0 || channel >= CHANNELS || s_Channels[channel].used)
        return ERROR_NO_CHANNEL;
    memset(&s_Channels[channel], 0, sizeof(s_Channels[channel]));
    s_Channels[channel].used = 1;
    s_Channels[channel].samples = samples;
    s_Channels[channel].format = format;
    return channel;
}

int sceAudioChRelease(int channel)
{
    s_Channels[channel].used = 0;
    return 0;
}

int sceAudioSetChannelDataLen(int channel, int samples)
{
    s_Channels[channel].samples = samples;
    return 0;
}

int sceAudioChangeChannelConfig(int channel, int format)
{
    s_Channels[channel].format = format;
    return 0;
}

int sceAudioGetChannelRestLength(int channel)
{
    int64_t rest = s_Channels[channel].end - GetNow();
    return rest > 0 ? (int)rest : 0;
}

static void AddToTimeline(const Channel *channel, int left, int right, const int16_t *data)
{
    const int isMono = channel->format == FORMAT_MONO;
    const int isEffects = Sas_HasFilled(data);
    int i;
    for (i = 0; i < channel->samples; i++) {
        int64_t position = channel->start + i;
        int *mix = s_Mix[position & (TIMELINE - 1)];
        if (position < s_Played)
            continue;
        mix[0] += data[isMono ? i : i * 2] * left / VOLUME_ONE;
        mix[1] += data[isMono ? i : i * 2 + 1] * right / VOLUME_ONE;
        if (isEffects) {
            int16_t *effect = s_Effects[position & (TIMELINE - 1)];
            effect[0] = Limit(data[i * 2] * left / VOLUME_ONE);
            effect[1] = Limit(data[i * 2 + 1] * right / VOLUME_ONE);
        }
    }
}

int sceAudioOutputPannedBlocking(int channel, int left, int right, const void *data)
{
    Channel *output = &s_Channels[channel];
    int64_t now;
    // One buffer plays while the next one waits. Without data the call waits for both.
    uint64_t ready = GetTimeOf(data ? output->start : output->end);
    Kernel_Enter();
    while (Kernel_WaitFor(output, ready, 0)) {
    }
    if (!data)
        return 0;
    now = GetNow();
    output->start = output->end && now < output->end + DELAY ? output->end : now;
    output->end = output->start + output->samples;
    AddToTimeline(output, left, right, data);
    return output->samples;
}

int sceAudioOutputBlocking(int channel, int volume, const void *data)
{
    return sceAudioOutputPannedBlocking(channel, volume, volume, data);
}
