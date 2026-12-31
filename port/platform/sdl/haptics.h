// The gamepad of the PlayStation 5 has a loudspeaker in each hand instead of motors. Over a cable it is a sound device with four channels,
// and the last two are the hands. Without a cable the system does not show it, and the gamepad vibrates like any other.
#ifndef PORT_HAPTICS_H
#define PORT_HAPTICS_H

#include <SDL3/SDL.h>

// Called again and again by the thread of the window, with 0 when there is no gamepad.
void Haptics_Update(SDL_Gamepad *gamepad);
// Returns 0 when the gamepad has to vibrate in the usual way.
int Haptics_Shake(float strength, int milliseconds);
// The sound effects of the game, signed 16-bit stereo at 44100 Hz
void Haptics_Write(const int16_t *effects, int frames, float strength);
void Haptics_Close(void);

#endif
