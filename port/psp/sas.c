// The PSP's sound mixer: up to 32 voices of compressed samples with pitch, volume and an envelope.
#include "echo.h"
#include "kernel.h"

#include <string.h>

#define VOICES 32
#define BLOCK_BYTES 16
#define BLOCK_SAMPLES 28
#define PITCH_ONE 0x1000
#define VOLUME_ONE 0x1000
#define HEIGHT_FULL 0x40000000
#define NEVER_ENDS 0x7F
#define RELEASE_SLOWEST 29
#define RELEASE_AT_ONCE 30
#define RELEASE_NEVER 31
#define SIZE_LINEAR 26
#define SIZE_SHRINK 22
#define ECHO_OFF (-1)
#define ECHO_LARGE_STUDIO 3
#define ERROR_BAD_VOICE ((int)0x80420010)
#define ERROR_BAD_GRAIN ((int)0x80420001)

// The second byte of a sample block.
enum {
    BLOCK_LOOP_END = 3,
    BLOCK_LOOP_START = 6,
    BLOCK_END = 7
};

typedef enum Phase {
    PHASE_OFF,
    PHASE_ATTACK,
    PHASE_DECAY,
    PHASE_SUSTAIN,
    PHASE_RELEASE
} Phase;

typedef struct Voice {
    const uint8_t *data;
    int size;
    int loops;
    int at;
    int loopAt;
    int samples[BLOCK_SAMPLES];
    int position;
    int step;
    int last, previous;
    int older;
    int pitch;
    int left, right;
    int echoLeft, echoRight;
    int isOver;
    Phase phase;
    int64_t height;
    uint32_t envelope;
    uint32_t envelope2;
} Voice;

// The buffers of the game, which it fills in turn
#define KEPT_BUFFERS 4
static const void *s_Buffers[KEPT_BUFFERS];
static unsigned s_NextBuffer;
static Voice s_Voices[VOICES];
static int s_Grain;
static int s_OutputMode;
static int s_IsDryOn = 1;
static int s_HasEcho;
static int s_IsEchoOn;
static int s_EchoLeft;
static int s_EchoRight;

int __sceSasInit(void *core, int grain, int voices, int outputMode, int rate)
{
    int i;
    (void)core;
    (void)voices;
    (void)rate;
    if (grain < 0x40 || grain > 0x800 || grain & 0x1F)
        return ERROR_BAD_GRAIN;
    memset(s_Voices, 0, sizeof(s_Voices));
    for (i = 0; i < VOICES; i++)
        s_Voices[i].pitch = PITCH_ONE;
    s_Grain = grain;
    s_OutputMode = outputMode;
    return 0;
}

int __sceSasSetVoice(void *core, int voice, const void *data, int size, int loops)
{
    Voice *v = &s_Voices[voice & (VOICES - 1)];
    (void)core;
    v->data = data;
    v->size = size;
    v->loops = loops;
    return 0;
}

int __sceSasSetPitch(void *core, int voice, int pitch)
{
    (void)core;
    s_Voices[voice & (VOICES - 1)].pitch = pitch;
    return 0;
}

int __sceSasSetVolume(void *core, int voice, int left, int right, int echoLeft, int echoRight)
{
    (void)core;
    s_Voices[voice & (VOICES - 1)].left = left;
    s_Voices[voice & (VOICES - 1)].right = right;
    s_Voices[voice & (VOICES - 1)].echoLeft = echoLeft;
    s_Voices[voice & (VOICES - 1)].echoRight = echoRight;
    return 0;
}

int __sceSasSetSimpleADSR(void *core, int voice, unsigned int first, unsigned int second)
{
    (void)core;
    s_Voices[voice & (VOICES - 1)].envelope = first;
    s_Voices[voice & (VOICES - 1)].envelope2 = second;
    return 0;
}

int __sceSasSetKeyOn(void *core, int voice)
{
    Voice *v = &s_Voices[voice & (VOICES - 1)];
    (void)core;
    if (!v->data)
        return ERROR_BAD_VOICE;
    v->at = 0;
    v->loopAt = 0;
    v->position = BLOCK_SAMPLES;
    v->step = 0;
    v->last = v->previous = v->older = 0;
    v->isOver = 0;
    v->height = 0;
    v->phase = PHASE_ATTACK;
    return 0;
}

int __sceSasSetKeyOff(void *core, int voice)
{
    Voice *v = &s_Voices[voice & (VOICES - 1)];
    (void)core;
    if (v->phase != PHASE_OFF)
        v->phase = PHASE_RELEASE;
    return 0;
}

// One bit per voice that is silent.
unsigned int __sceSasGetEndFlag(void *core)
{
    unsigned int flags = 0;
    int i;
    (void)core;
    for (i = 0; i < VOICES; i++) {
        if (s_Voices[i].phase == PHASE_OFF)
            flags |= 1u << i;
    }
    return flags;
}

int __sceSasGetPauseFlag(void *core)
{
    (void)core;
    return 0;
}

int __sceSasGetOutputmode(void *core)
{
    (void)core;
    return s_OutputMode;
}

int __sceSasGetAllEnvelopeHeights(void *core, int *heights)
{
    int i;
    (void)core;
    for (i = 0; i < VOICES; i++)
        heights[i] = (int)s_Voices[i].height;
    return 0;
}

// Returns 0 after the last block.
static int DecodeBlock(Voice *v)
{
    static const int filters[5][2] = {{0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60}};
    const uint8_t *block = v->data + v->at;
    int shift, filter, flag, i;
    if (v->isOver || v->at + BLOCK_BYTES > v->size)
        return 0;
    shift = block[0] & 15;
    filter = block[0] >> 4 > 4 ? 4 : block[0] >> 4;
    flag = block[1];
    if (flag == BLOCK_END)
        return 0;
    if (flag == BLOCK_LOOP_START)
        v->loopAt = v->at;
    for (i = 0; i < BLOCK_SAMPLES; i++) {
        int nibble = block[2 + i / 2] >> (i & 1) * 4 & 15;
        int sample = (int16_t)(nibble << 12) >> shift;
        sample += (v->previous * filters[filter][0] + v->older * filters[filter][1]) >> 6;
        sample = sample < -32768 ? -32768 : sample > 32767 ? 32767 : sample;
        v->older = v->previous;
        v->previous = sample;
        v->samples[i] = sample;
    }
    v->at += BLOCK_BYTES;
    if (flag == BLOCK_LOOP_END && v->loops)
        v->at = v->loopAt;
    else if (flag == BLOCK_LOOP_END || flag == 1)
        v->isOver = 1;
    v->position = 0;
    return 1;
}

// Speeds are stored like on the PlayStation, two bits of step and five bits of shift, but the PSP's are slower.
static int64_t GetSpeed(unsigned int value, int size)
{
    int64_t speed;
    value &= 0x7F;
    if (value == NEVER_ENDS)
        return 0;
    speed = (int64_t)(7 - (int)(value & 3)) << size >> (value >> 2);
    return speed ? speed : 1;
}

static int64_t GetReleaseSpeed(unsigned int value, int shrinks)
{
    if (value == RELEASE_NEVER)
        return 0;
    if (shrinks)
        return (int64_t)HEIGHT_FULL / 2 >> value | 1;
    if (value == RELEASE_AT_ONCE)
        return HEIGHT_FULL;
    return value == RELEASE_SLOWEST ? 1 : (int64_t)HEIGHT_FULL / 4 >> value;
}

static int64_t Shrink(int64_t height, int64_t speed)
{
    return height - (height * speed / HEIGHT_FULL + (speed != 0));
}

static void MoveEnvelope(Voice *v)
{
    int64_t floor;
    int64_t speed;
    switch (v->phase) {
    case PHASE_ATTACK:
        speed = GetSpeed(v->envelope >> 8, SIZE_LINEAR);
        if (v->envelope & 0x8000 && v->height > HEIGHT_FULL / 4 * 3)
            speed /= 4;
        v->height += speed;
        if (v->height >= HEIGHT_FULL) {
            v->height = HEIGHT_FULL;
            v->phase = PHASE_DECAY;
        }
        break;
    case PHASE_DECAY:
        floor = (int64_t)((v->envelope & 15) + 1) << 26;
        v->height = Shrink(v->height, (int64_t)HEIGHT_FULL / 2 >> (v->envelope >> 4 & 15));
        if (v->height <= floor) {
            v->height = floor;
            v->phase = PHASE_SUSTAIN;
        }
        break;
    case PHASE_SUSTAIN:
        switch (v->envelope2 >> 14 & 3) {
        case 0:
            v->height += GetSpeed(v->envelope2 >> 6, SIZE_LINEAR);
            break;
        case 1:
            v->height -= GetSpeed(v->envelope2 >> 6, SIZE_LINEAR);
            break;
        case 2:
            speed = GetSpeed(v->envelope2 >> 6, SIZE_LINEAR);
            v->height += v->height > HEIGHT_FULL / 4 * 3 ? speed / 4 : speed;
            break;
        default:
            v->height = Shrink(v->height, GetSpeed(v->envelope2 >> 6, SIZE_SHRINK));
            break;
        }
        break;
    case PHASE_RELEASE:
        speed = GetReleaseSpeed(v->envelope2 & 31, v->envelope2 & 32);
        v->height = v->envelope2 & 32 ? Shrink(v->height, speed) : v->height - speed;
        break;
    default:
        break;
    }
    if (v->height > HEIGHT_FULL)
        v->height = HEIGHT_FULL;
    if (v->height <= 0) {
        v->height = 0;
        if (v->phase != PHASE_ATTACK)
            v->phase = PHASE_OFF;
    }
}

static void MixVoice(Voice *v, int *mix, int *echo)
{
    int i;
    for (i = 0; i < s_Grain && v->phase != PHASE_OFF; i++) {
        int next;
        int64_t sample;
        while (v->step >= PITCH_ONE || v->position == BLOCK_SAMPLES) {
            if (v->position == BLOCK_SAMPLES && !DecodeBlock(v)) {
                v->phase = PHASE_OFF;
                v->height = 0;
                return;
            }
            if (v->step < PITCH_ONE)
                break;
            v->last = v->samples[v->position++];
            v->step -= PITCH_ONE;
        }
        next = v->position < BLOCK_SAMPLES ? v->samples[v->position] : v->last;
        sample = v->last + ((next - v->last) * v->step >> 12);
        sample = sample * v->height / HEIGHT_FULL;
        mix[i * 2] += (int)(sample * v->left / VOLUME_ONE);
        mix[i * 2 + 1] += (int)(sample * v->right / VOLUME_ONE);
        echo[i * 2] += (int)(sample * v->echoLeft / VOLUME_ONE);
        echo[i * 2 + 1] += (int)(sample * v->echoRight / VOLUME_ONE);
        v->step += v->pitch;
        MoveEnvelope(v);
    }
}

int __sceSasRevType(void *core, int type)
{
    (void)core;
    if (type != ECHO_OFF && type != ECHO_LARGE_STUDIO)
        Kernel_Log("echo %d is not written", type);
    s_HasEcho = type == ECHO_LARGE_STUDIO;
    Echo_Reset();
    return 0;
}

// Delay and feedback, which only some kinds of echo have.
int __sceSasRevParam(void *core, int delay, int feedback)
{
    (void)core;
    (void)delay;
    (void)feedback;
    return 0;
}

int __sceSasRevEVOL(void *core, int left, int right)
{
    (void)core;
    s_EchoLeft = left;
    s_EchoRight = right;
    return 0;
}

int __sceSasRevVON(void *core, int isDryOn, int isEchoOn)
{
    (void)core;
    s_IsDryOn = isDryOn;
    s_IsEchoOn = isEchoOn;
    return 0;
}

static int Limit(int value)
{
    return value < -32768 ? -32768 : value > 32767 ? 32767 : value;
}

int Sas_HasFilled(const void *buffer)
{
    int i;
    for (i = 0; i < KEPT_BUFFERS; i++) {
        if (buffer && s_Buffers[i] == buffer)
            return 1;
    }
    return 0;
}

int __sceSasCore(void *core, int16_t *out)
{
    static int mix[0x800 * 2];
    static int echo[0x800 * 2];
    int i;
    (void)core;
    s_Buffers[s_NextBuffer++ % KEPT_BUFFERS] = out;
    memset(mix, 0, s_Grain * 2 * sizeof(mix[0]));
    memset(echo, 0, s_Grain * 2 * sizeof(echo[0]));
    for (i = 0; i < VOICES; i++)
        MixVoice(&s_Voices[i], mix, echo);
    for (i = 0; i < s_Grain * 2; i += 2) {
        int answer[2] = {0, 0};
        if (s_HasEcho && s_IsEchoOn)
            Echo_Run(echo[i], echo[i + 1], answer);
        out[i] = Limit((s_IsDryOn ? mix[i] : 0) + answer[0] * s_EchoLeft / VOLUME_ONE);
        out[i + 1] = Limit((s_IsDryOn ? mix[i + 1] : 0) + answer[1] * s_EchoRight / VOLUME_ONE);
    }
    return 0;
}
