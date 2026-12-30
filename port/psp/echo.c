// The echo unit the PSP took over from the PlayStation, after the formula and settings on psx-spx.consoledev.net.
// It works at half the sample rate, in a ring of memory that holds the past of both sides.
#include "echo.h"

#include <stdint.h>
#include <string.h>

// The "large studio", the only setting the game uses. Places are in samples.
#define RING 0x37F0
#define PLACE(x) ((x) * 4)
#define ONE 0x8000
#define IIR 0x6F60
#define WALL (-0x5980)
#define APF1 0x5680
#define APF2 0x52C0
#define APF1_BACK PLACE(0xE3)
#define APF2_BACK PLACE(0xA9)
#define FILTER_SIZE 39
#define FILTER_CENTER 19

// The two sides are 0 and 1. The other side's wall is where the sound crosses over.
typedef struct Side {
    int same, sameWall;
    int cross, crossWall;
    int comb[4];
    int apf1, apf2;
} Side;

static const Side s_Sides[2] = {
    {PLACE(0xDFB), PLACE(0xB59), PLACE(0x8D9), PLACE(0x5EA), {PLACE(0xD09), PLACE(0xBD9), PLACE(0x7EC), PLACE(0x6EF)},
        PLACE(0x31C), PLACE(0x154)},
    {PLACE(0xB58), PLACE(0x8DA), PLACE(0x5E9), PLACE(0x31D), {PLACE(0xA3C), PLACE(0x973), PLACE(0x4B0), PLACE(0x3D2)},
        PLACE(0x238), PLACE(0xAA)},
};
static const int s_CombVolumes[4] = {0x4FA8, -0x4320, 0x4510, -0x4110};
// Every second number of the filter between the two rates; the ones between are 0 except the center, which is a half.
static const int s_Filter[FILTER_SIZE / 2 + 1] = {
    -1, 2, -10, 35, -103, 266, -616, 1332, -2960, 10246, 10246, -2960, 1332, -616, 266, -103, 35, -10, 2, -1};

static int16_t s_Ring[RING];
static int s_At;
static int s_IsSecond;
static int s_Heard[2][FILTER_SIZE];
static int s_Answer[2][FILTER_SIZE / 2 + 1];

void Echo_Reset(void)
{
    memset(s_Ring, 0, sizeof(s_Ring));
    memset(s_Heard, 0, sizeof(s_Heard));
    memset(s_Answer, 0, sizeof(s_Answer));
    s_At = s_IsSecond = 0;
}

static int Limit(int value)
{
    return value < -32768 ? -32768 : value > 32767 ? 32767 : value;
}

static int Times(int value, int volume)
{
    return (int)((int64_t)value * volume / ONE);
}

static int Get(int place)
{
    return s_Ring[(s_At + place + RING) % RING];
}

static void Put(int place, int value)
{
    s_Ring[(s_At + place) % RING] = Limit(value);
}

static void Reflect(int place, int input, int wall)
{
    const int before = Get(place - 1);
    Put(place, Times(Limit(input + Times(Get(wall), WALL) - before), IIR) + before);
}

static int PassAll(int value, int place, int back, int volume)
{
    const int old = Get(place - back);
    value = Limit(value - Times(old, volume));
    Put(place, value);
    return Limit(Times(value, volume) + old);
}

static void Step(const int input[2], int output[2])
{
    int i, k;
    for (i = 0; i < 2; i++)
        Reflect(s_Sides[i].same, input[i], s_Sides[i].sameWall);
    for (i = 0; i < 2; i++)
        Reflect(s_Sides[i].cross, input[i], s_Sides[!i].crossWall);
    for (i = 0; i < 2; i++) {
        int sum = 0;
        for (k = 0; k < 4; k++)
            sum += Times(Get(s_Sides[i].comb[k]), s_CombVolumes[k]);
        sum = PassAll(Limit(sum), s_Sides[i].apf1, APF1_BACK, APF1);
        output[i] = PassAll(sum, s_Sides[i].apf2, APF2_BACK, APF2);
    }
    s_At = (s_At + 1) % RING;
}

static int Filter(const int *newest, int step)
{
    int sum = 0;
    int i;
    for (i = 0; i <= FILTER_SIZE / 2; i++)
        sum += newest[-i * step] * s_Filter[i];
    return sum;
}

void Echo_Run(int left, int right, int out[2])
{
    const int input[2] = {left, right};
    int i;
    for (i = 0; i < 2; i++) {
        memmove(s_Heard[i], s_Heard[i] + 1, (FILTER_SIZE - 1) * sizeof(int));
        // The unit takes the sound in with its sign turned.
        s_Heard[i][FILTER_SIZE - 1] = -Limit(input[i]);
    }
    if (!s_IsSecond) {
        int half[2];
        int answer[2];
        for (i = 0; i < 2; i++)
            half[i] = Limit((Filter(&s_Heard[i][FILTER_SIZE - 1], 2) + s_Heard[i][FILTER_CENTER] * (ONE / 2)) / ONE);
        Step(half, answer);
        for (i = 0; i < 2; i++) {
            memmove(s_Answer[i], s_Answer[i] + 1, FILTER_SIZE / 2 * sizeof(int));
            s_Answer[i][FILTER_SIZE / 2] = answer[i];
        }
    }
    for (i = 0; i < 2; i++) {
        // Between two answers the filter fills in; on them only its center counts.
        out[i] = s_IsSecond ? s_Answer[i][FILTER_SIZE / 4 + 1]
                            : Limit(Filter(&s_Answer[i][FILTER_SIZE / 2], 1) / (ONE / 2));
    }
    s_IsSecond = !s_IsSecond;
}
