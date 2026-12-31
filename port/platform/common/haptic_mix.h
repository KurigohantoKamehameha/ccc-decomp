// What hands feel, for gamepads that play it like sound. The game has nothing of its own for that, so it is made from its sound effects:
// how they begin counts, and what goes on evenly is left out. Shakes of the camera are added as a rumble.
#ifndef PORT_HAPTIC_MIX_H
#define PORT_HAPTIC_MIX_H

#include <stdint.h>

#define HAPTIC_RATE 44100
// The gamepad's own speaker, which stays silent, and the left and right hand
#define HAPTIC_CHANNELS 4

typedef struct HapticSide {
    float low, lower;
    float loud, usual;
} HapticSide;

typedef struct HapticMix {
    HapticSide sides[2];
    float shake, wantedShake;
    int shakeFrames;
    unsigned position;
} HapticMix;

// From 0 to 1. A new shake replaces the one before.
void HapticMix_Shake(HapticMix *mix, float strength, int milliseconds);
// Effects are signed 16-bit stereo. The strength goes from 0 to 1.
void HapticMix_Run(HapticMix *mix, const int16_t *effects, int frames, float strength, float *out);

#endif
