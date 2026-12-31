#ifndef PORT_HARDWARE_H
#define PORT_HARDWARE_H

#include "../platform/graphics.h"
#include "ge.h"

#ifdef __cplusplus
extern "C" {
#endif
// Whether a graphics card draws.
int Hardware_IsOn(void);
// What the chosen shape of the picture adds on each side, in points of the PSP's screen
void Hardware_GetMargins(int *x, int *y);
// How far something in a page of the menu goes to the right to be at its side of a wide picture
int Hardware_GetMenuMove(float x, float y, int place);
// Whether that is new, so that nothing worked out before is of use
int Hardware_HasNewMargins(void);
// Lets the graphics card draw from now on. Returns 0 when there is no graphics card; then the software renderer stays.
int Hardware_Start(const GraphicsDevice *device, const GraphicsOptions *options);
#ifdef __cplusplus
}
#endif

#endif
