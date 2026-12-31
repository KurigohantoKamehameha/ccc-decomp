// Hiding the interface, and photo mode: the game stands still while the player looks for a picture.
#ifndef PORT_PHOTO_MODE_H
#define PORT_PHOTO_MODE_H

// Once per step, before the game moves on. While photo mode is on it draws the picture itself and returns true.
bool PhotoMode_DrawFrame();
// After the buttons were read: whoever hid the text gets it back with the first press, and only that.
void PhotoMode_CheckButtons();
bool PhotoMode_HidesInterface();

#endif
