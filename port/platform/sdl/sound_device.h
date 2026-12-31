// The devices sound can come out of. Their numbers change with every start, so the settings keep one made from the name.
#ifndef PORT_SOUND_DEVICE_H
#define PORT_SOUND_DEVICE_H

#include <SDL3/SDL.h>

// The default one for 0, and while the wanted one is not there.
SDL_AudioDeviceID Sound_FindDevice(int wanted);
// The index counts from 0. Returns 0 after the last one.
int Sound_GetDeviceChoice(int index, int *value, char *name, int size);

#endif
