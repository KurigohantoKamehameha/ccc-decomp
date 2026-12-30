#ifndef PORT_HARDWARE_H
#define PORT_HARDWARE_H

#include "../platform/graphics.h"
#include "ge.h"

// Lets the graphics card draw from now on. The picture gets this many times the points of the PSP's in both directions.
// Returns 0 when there is no graphics card; then the software renderer stays.
int Hardware_Start(const GraphicsDevice *device, int scale);

#endif
