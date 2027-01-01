#include "turn_kinds.h"

#ifdef TURNS_FILES

#define IMAGE_SIZE 0x20
#define PALETTE_SIZE 0x10

enum {
    IMAGE_TILED = 1
};

enum {
    PIXELS_8888 = 3,
    PIXELS_4_BITS,
    PIXELS_8_BITS,
    PIXELS_16_BITS,
    PIXELS_32_BITS,
    PIXELS_DXT1,
    PIXELS_DXT3,
    PIXELS_DXT5
};

static void TurnPixels(TurnFile *file, int at, int size, int format)
{
    int i;
    switch (format) {
    case PIXELS_8888:
    case PIXELS_32_BITS:
        Turn_Words(file, at, size / 4);
        break;
    case PIXELS_4_BITS:
    case PIXELS_8_BITS:
        Turn_Bytes(file, at, size);
        break;
    // The bits that choose a color, then two colors
    case PIXELS_DXT1:
        for (i = 0; i + 8 <= size; i += 8) {
            Turn_Words(file, at + i, 1);
            Turn_Halves(file, at + i + 4, 2);
        }
        break;
    case PIXELS_DXT3:
    case PIXELS_DXT5:
        for (i = 0; i + 16 <= size; i += 16) {
            Turn_Words(file, at + i, 1);
            Turn_Halves(file, at + i + 4, 2);
            if (format == PIXELS_DXT3) {
                Turn_Halves(file, at + i + 8, 4);
            } else {
                Turn_Words(file, at + i + 8, 1);
                Turn_Halves(file, at + i + 12, 1);
                Turn_Bytes(file, at + i + 14, 2);
            }
        }
        break;
    default:
        Turn_Halves(file, at, size / 2);
        break;
    }
}

static int TurnImage(TurnFile *file, int image)
{
    Turn_Halves(file, image, 6);
    Turn_Words(file, image + 0xC, 5);
    return Turn_Get4(file, image + 0xC);
}

static int TurnPalette(TurnFile *file, int palette)
{
    Turn_Halves(file, palette, 2);
    Turn_Words(file, palette + 4, 3);
    return Turn_Get4(file, palette + 4);
}

// In packs of textures and effects everything follows each other, and the game sets the pointers.
void Turn_Texture(TurnFile *file)
{
    const int imageCount = Turn_Get4(file, 0);
    const int paletteCount = Turn_Get4(file, 4);
    const int isTiled = Turn_Get4(file, 0x10 + 0x14) & IMAGE_TILED;
    int at = 0x10 + imageCount * IMAGE_SIZE;
    int palettes, i;
    Turn_Words(file, 0, 4);
    for (i = 0; i < imageCount && !file->wrong; i++) {
        const int image = 0x10 + i * IMAGE_SIZE;
        const int size = TurnImage(file, image);
        TurnPixels(file, at, size, Turn_Get2(file, image));
        at += size;
    }
    palettes = at;
    at += paletteCount * PALETTE_SIZE;
    for (i = 0; i < paletteCount && !file->wrong; i++) {
        const int palette = palettes + i * PALETTE_SIZE;
        const int size = TurnPalette(file, palette);
        TurnPixels(file, at, size, Turn_Get2(file, palette));
        at += size;
    }
    if (isTiled) {
        const int count = Turn_Get4(file, at) * Turn_Get4(file, at + 4);
        Turn_Halves(file, at + 8, 2);
        Turn_Words(file, at, 5);
        Turn_Halves(file, at + 0x14, count);
    }
}

// In models all pointers are distances.
void Turn_TextureAt(TurnFile *file, int at)
{
    const int imageCount = Turn_Get4(file, at);
    const int paletteCount = Turn_Get4(file, at + 4);
    const int images = Turn_Pointer(file, at + 8);
    const int palettes = Turn_Pointer(file, at + 0xC);
    int i;
    Turn_Words(file, at, 2);
    for (i = 0; i < imageCount && !file->wrong; i++) {
        const int image = images + i * IMAGE_SIZE;
        const int pixels = Turn_Pointer(file, image + 0x10);
        const int size = TurnImage(file, image);
        TurnPixels(file, pixels, size, Turn_Get2(file, image));
    }
    for (i = 0; i < paletteCount && !file->wrong; i++) {
        const int palette = palettes + i * PALETTE_SIZE;
        const int colors = Turn_Pointer(file, palette + 0xC);
        const int size = TurnPalette(file, palette);
        TurnPixels(file, colors, size, Turn_Get2(file, palette));
    }
}

#endif
