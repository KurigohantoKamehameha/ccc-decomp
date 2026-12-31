#include "small_picture.h"

static uint16_t s_Picture[SMALL_POINTS];
static int s_IsWanted;
static int s_IsThere;

void SmallPicture_Request(void)
{
    s_IsWanted = 1;
}

int SmallPicture_IsWanted(void)
{
    return s_IsWanted;
}

// The average of everything that falls on one point
static uint16_t Mix(const uint32_t *pixels, int stride, int left, int top, int right, int bottom)
{
    uint32_t red = 0, green = 0, blue = 0;
    const uint32_t count = (right - left) * (bottom - top);
    int x, y;
    for (y = top; y < bottom; y++) {
        for (x = left; x < right; x++) {
            const uint32_t color = pixels[y * stride + x];
            red += color & 255;
            green += color >> 8 & 255;
            blue += color >> 16 & 255;
        }
    }
    return (uint16_t)(red / count >> 3 | green / count >> 2 << 5 | blue / count >> 3 << 11);
}

void SmallPicture_Take(const uint32_t *pixels, int width, int height)
{
    // The middle of a picture that is wider or higher
    const int usedWidth = width * SMALL_HEIGHT > height * SMALL_WIDTH ? height * SMALL_WIDTH / SMALL_HEIGHT : width;
    const int usedHeight = width * SMALL_HEIGHT > height * SMALL_WIDTH ? height : width * SMALL_HEIGHT / SMALL_WIDTH;
    const int startX = (width - usedWidth) / 2;
    const int startY = (height - usedHeight) / 2;
    int x, y;
    s_IsWanted = 0;
    if (usedWidth < SMALL_WIDTH || usedHeight < SMALL_HEIGHT)
        return;
    for (y = 0; y < SMALL_HEIGHT; y++) {
        const int top = startY + y * usedHeight / SMALL_HEIGHT;
        const int bottom = startY + (y + 1) * usedHeight / SMALL_HEIGHT;
        for (x = 0; x < SMALL_WIDTH; x++)
            s_Picture[y * SMALL_WIDTH + x] = Mix(pixels, width, startX + x * usedWidth / SMALL_WIDTH, top,
                startX + (x + 1) * usedWidth / SMALL_WIDTH, bottom);
    }
    s_IsThere = 1;
}

const uint16_t *SmallPicture_Get(void)
{
    return s_IsThere ? s_Picture : 0;
}
