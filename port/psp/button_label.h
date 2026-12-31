// What the player presses for a button of the PSP. It only changes between two pictures.
#ifndef PORT_BUTTON_LABEL_H
#define PORT_BUTTON_LABEL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
// The name of Platform_GetButtonLabel, and whether it is one of a gamepad
const char *ButtonLabel_Get(uint32_t button, int *isGamepad);
#ifdef __cplusplus
}
#endif

#endif
