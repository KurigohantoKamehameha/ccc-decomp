// Sound channels. They keep the right time, because threads of the game wait for them. Nothing is heard yet.
#include "kernel.h"

#define CHANNELS 8
#define SAMPLE_RATE 44100
#define ERROR_NO_CHANNEL ((int)0x80260005)

typedef struct Channel {
    int used;
    int samples;
    int format;
    uint64_t busyUntil;
} Channel;

static Channel s_Channels[CHANNELS];

int sceAudioChReserve(int channel, int samples, int format)
{
    if (channel < 0) {
        for (channel = CHANNELS - 1; channel >= 0 && s_Channels[channel].used; channel--) {
        }
    }
    if (channel < 0 || channel >= CHANNELS || s_Channels[channel].used)
        return ERROR_NO_CHANNEL;
    s_Channels[channel].used = 1;
    s_Channels[channel].samples = samples;
    s_Channels[channel].format = format;
    s_Channels[channel].busyUntil = 0;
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
    uint64_t now = Kernel_GetTime();
    uint64_t end = s_Channels[channel].busyUntil;
    return end > now ? (int)((end - now) * SAMPLE_RATE / 1000000) : 0;
}

int sceAudioOutputPannedBlocking(int channel, int left, int right, const void *data)
{
    Channel *output = &s_Channels[channel];
    uint64_t now;
    (void)left;
    (void)right;
    Kernel_Enter();
    while (Kernel_WaitFor(output, output->busyUntil, 0)) {
    }
    // Without data the call only waits for the last buffer.
    if (!data)
        return 0;
    now = Kernel_GetTime();
    // One buffer plays while the next one waits.
    output->busyUntil = (output->busyUntil && now < output->busyUntil + VBLANK_MICROSECONDS ? output->busyUntil : now) +
                        (uint64_t)output->samples * 1000000 / SAMPLE_RATE;
    return output->samples;
}

int sceAudioOutputBlocking(int channel, int volume, const void *data)
{
    return sceAudioOutputPannedBlocking(channel, volume, volume, data);
}
