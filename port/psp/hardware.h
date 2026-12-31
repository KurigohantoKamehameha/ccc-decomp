#ifndef PORT_HARDWARE_H
#define PORT_HARDWARE_H

#include "../platform/graphics.h"
#include "ge.h"

// Lets the graphics card draw from now on. Returns 0 when there is no graphics card; then the software renderer stays.
#ifdef __cplusplus
extern "C" {
#endif
// Whether a graphics card draws.
int Hardware_IsOn(void);
int Hardware_Start(const GraphicsDevice *device, const GraphicsOptions *options);
#ifdef __cplusplus
}
#endif

#endif
