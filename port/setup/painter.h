// Draws the window of the installation: smooth shapes and letters of any size, in memory. Places and sizes are in points of a picture
// of 480 x 272, which lies in the middle of the window and is as large as fits.
#ifndef PORT_PAINTER_H
#define PORT_PAINTER_H

#include <stdint.h>

#define PAINTER_WIDTH 480
#define PAINTER_HEIGHT 272

typedef enum PainterFont {
    // Japanese and longer texts
    FONT_TEXT,
    // Titles and buttons in Latin letters; what it lacks comes from the other one
    FONT_TITLE,
    // Chinese, which writes some letters differently
    FONT_CHINESE
} PainterFont;

// Colours are 0xAARRGGBB.
// Starts a picture for a window of this size. Returns 0 when there is no memory.
int Painter_Start(int width, int height);
// The finished picture: rows from the top, red in the lowest byte
const uint32_t *Painter_GetPixels(void);
// The whole window, also beside the 480 x 272 points
void Painter_FillWindow(uint32_t color);
void Painter_FillBox(float x, float y, float width, float height, float round, uint32_t color);
void Painter_DrawFrame(float x, float y, float width, float height, float round, float thickness, uint32_t color);
void Painter_DrawLine(float x, float y, float toX, float toY, float thickness, uint32_t color);
// The place is the left end of the line the letters stand on.
void Painter_DrawText(PainterFont font, float size, float x, float y, uint32_t color, const char *text);
float Painter_GetTextWidth(PainterFont font, float size, const char *text);
// Breaks the text where it gets too wide, also between Japanese letters. Returns the number of lines.
int Painter_DrawParagraph(PainterFont font, float size, float x, float y, float width, float lineHeight, uint32_t color, const char *text);

#endif
