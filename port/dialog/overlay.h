// Draws the system's own windows over the finished picture, with the renderer and the font of the game.
#ifndef PORT_OVERLAY_H
#define PORT_OVERLAY_H

#include "../compat/label.h"

#include <stdint.h>

void Overlay_Begin(void);
void Overlay_End(void);
// Where the next shapes go when the picture is wider or higher than that of the PSP
void Overlay_Place(LabelPlace place);
// Colours have red in the lowest byte and the opacity in the highest.
void Overlay_Fill(int x, int y, int width, int height, uint32_t color);
// The lower edge is moved to the side by slant, and the colour goes from left to right.
void Overlay_Slope(int x, int y, int width, int height, int slant, uint32_t left, uint32_t right);
// Pixels with 16 bits and red in the lowest ones, in rows of 256.
void Overlay_Picture(int x, int y, int width, int height, const uint16_t *pixels, int pixelWidth, int pixelHeight);
// Text is UTF-8. Lines end at '\n' and at the width; what does not fit into the height is left out. Returns the lines drawn.
int Overlay_Text(int x, int y, int width, int height, int size, uint32_t color, const char *text);
int Overlay_GetTextWidth(int size, const char *text);

#endif
