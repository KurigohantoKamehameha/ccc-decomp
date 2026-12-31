#include "haptic_mix.h"

#include <math.h>

#define TURN 6.2831853f
// How far a value goes to its goal with every sample, for a time in seconds
#define STEP(seconds) (1.0f / ((seconds) * HAPTIC_RATE))
// Hands feel little above 200 Hz.
#define LOW_STEP (TURN * 180 / HAPTIC_RATE)
// Heavy hits also shake the camera, so the sounds themselves stay light.
#define LOW_GAIN 2.5f
#define RISE_STEP STEP(0.001f)
#define FALL_STEP STEP(0.04f)
#define USUAL_STEP STEP(0.4f)
// High sounds, such as those of the menus, have nothing low in them. They become a short knock.
#define KNOCK_RATE 150
#define KNOCK_GAIN 0.3f
#define SILENCE 0.002f
#define SHAKE_RATE 60
#define SHAKE_GAIN 0.9f
// A little faster in one hand than in the other, so that it feels rough
#define SHAKE_DIFFERENCE 7
#define SHAKE_RISE STEP(0.004f)
#define SHAKE_FALL STEP(0.05f)

void HapticMix_Shake(HapticMix *mix, float strength, int milliseconds)
{
    mix->wantedShake = strength;
    mix->shakeFrames = milliseconds * (HAPTIC_RATE / 100) / 10;
}

static float GetWave(unsigned position, int rate)
{
    // All rates are whole numbers, so every wave begins again after a second.
    return sinf(TURN * (float)(position * (unsigned)rate % HAPTIC_RATE) / HAPTIC_RATE);
}

static float FeelEffect(HapticSide *side, float sample, float knock)
{
    const float size = fabsf(sample);
    float sudden;
    side->low += (sample - side->low) * LOW_STEP;
    side->lower += (side->low - side->lower) * LOW_STEP;
    side->loud += (size - side->loud) * (size > side->loud ? RISE_STEP : FALL_STEP);
    side->usual += (side->loud - side->usual) * USUAL_STEP;
    sudden = side->loud - side->usual;
    if (sudden < SILENCE)
        return 0;
    return side->lower * LOW_GAIN * sudden / side->loud + knock * KNOCK_GAIN * sudden;
}

static float Limit(float value)
{
    return value > 1 ? 1 : value < -1 ? -1 : value;
}

void HapticMix_Run(HapticMix *mix, const int16_t *effects, int frames, float strength, float *out)
{
    int i, hand;
    for (i = 0; i < frames; i++) {
        const float wanted = mix->shakeFrames > 0 ? mix->wantedShake : 0;
        const float knock = GetWave(mix->position, KNOCK_RATE);
        mix->shakeFrames -= mix->shakeFrames > 0;
        mix->shake += (wanted - mix->shake) * (wanted > mix->shake ? SHAKE_RISE : SHAKE_FALL);
        *out++ = 0;
        *out++ = 0;
        for (hand = 0; hand < 2; hand++) {
            const float shake = mix->shake > SILENCE
                ? mix->shake * SHAKE_GAIN * GetWave(mix->position, SHAKE_RATE + hand * SHAKE_DIFFERENCE)
                : 0;
            *out++ = Limit((FeelEffect(&mix->sides[hand], *effects++ / 32768.0f, knock) + shake) * strength);
        }
        mix->position = (mix->position + 1) % HAPTIC_RATE;
    }
}
